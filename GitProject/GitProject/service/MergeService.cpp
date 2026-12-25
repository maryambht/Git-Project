
#include "MergeService.h"
#include "../algorithms/Hasher.h"
#include "../dataStructers/MyHashMap.h"
#include "../exception/VcsException.h"

MergeService::MergeService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace,
    CommitService& commitService,
    DiffEngine& diffEngine
) : repo(repo),
storage(storage),
workspace(workspace),
commitService(commitService),
diffEngine(diffEngine) {
}

Commit* MergeService::getCommit(const string& commitId) {
    Commit* commit = repo.getCommits().search(commitId);

    if (commit == NULL)
        throw VcsException("commit not found: " + commitId);

    return commit;
}

bool MergeService::isInHistory(
    const string& commitId,
    const string& fromId
) {
    string currentId = fromId;

    while (!currentId.empty()) {
        if (currentId == commitId)
            return true;

        currentId = getCommit(currentId)->getParentHash();
    }

    return false;
}

string MergeService::findCommonAncestor(
    const string& ourId,
    const string& theirId
) {
    MyHashMap<string> ourHistory;

    string currentId = ourId;

    while (!currentId.empty()) {
        ourHistory.insert(currentId, currentId);
        currentId = getCommit(currentId)->getParentHash();
    }

    currentId = theirId;

    while (!currentId.empty()) {
        if (ourHistory.search(currentId) != NULL)
            return currentId;

        currentId = getCommit(currentId)->getParentHash();
    }

    return "";
}

void MergeService::handleChange(
    const string& path,
    ChangeType::Type sourceChange,
    const string& baseHash,
    const string& sourceHash,
    Commit* ours,
    const string& theirId,
    MergeState& state
) {
    TrackedFile* ourFile = ours->getFiles().search(path);

    string ourHash = "";

    if (ourFile != NULL)
        ourHash = ourFile->getFileHash();

    bool deletedInSource =
        (sourceChange == ChangeType::DELETED);

    bool alreadyApplied = false;

    if (deletedInSource) {
        if (ourFile == NULL)
            alreadyApplied = true;
    }
    else {
        if (ourFile != NULL && ourHash == sourceHash)
            alreadyApplied = true;
    }

    if (alreadyApplied)
        return;

    bool untouchedByOurs = false;

    if (sourceChange == ChangeType::ADDED) {
        if (ourFile == NULL)
            untouchedByOurs = true;
    }
    else {
        if (ourFile != NULL && ourHash == baseHash)
            untouchedByOurs = true;
    }

    if (untouchedByOurs) {
        if (deletedInSource) {
            workspace.stageDeletion(path);
        }
        else {
            ChangeType::Type type = ChangeType::MODIFIED;

            if (ourFile == NULL)
                type = ChangeType::ADDED;

            workspace.stageCommitVersion(theirId, path, type);
        }

        return;
    }

    string oursContent = "";

    if (ourFile != NULL) {
        oursContent = workspace.readCommitContent(
            ours->getCommitHash(),
            path
        );
    }

    string theirsContent = "";

    if (!deletedInSource) {
        theirsContent = workspace.readCommitContent(
            theirId,
            path
        );
    }

    string merged;

    if (ourFile != NULL && !deletedInSource) {

        bool hasConflict = false;

        if (sourceChange == ChangeType::ADDED) {
            merged = diffEngine.mergeWithoutBase(
                oursContent, theirsContent, hasConflict);
        }
        else {
            merged = diffEngine.mergeLines(
                workspace.readCommitContent(state.getMergeBaseCommitId(), path),
                oursContent, theirsContent, hasConflict);
        }

        if (!hasConflict) {
            if (merged != oursContent) {
                storage.writeWorkingFile(path, merged);
                storage.writeStagedFile(path, merged);
                repo.getStaging().add(StagedFile(
                    path,
                    ChangeType(ChangeType::MODIFIED),
                    Hasher::hashBlob(merged)));
            }
            return;
        }
    }
    else {
        // deleted on one side and modified on the other
        merged = diffEngine.createConflict(oursContent, theirsContent);
    }

    storage.writeWorkingFile(path, merged);

    state.addConflict(
        Conflict(
            path,
            ourHash,
            deletedInSource ? "" : sourceHash
        )
    );
}

MergeService::MergeResult MergeService::merge(
    const string& source,
    MyArrayList<string>& conflictPaths
) {
    conflictPaths.clear();

    workspace.checkRepositoryExists();

    if (!repo.getConfig().isRegistered())
        throw VcsException("user is not registered, run: git register");

    if (!repo.hasCommits())
        throw VcsException("No commits yet");

    if (repo.isHeadDetached())
        throw VcsException("cannot merge in detached HEAD");

    if (repo.isMerging())
        throw VcsException(
            "merge already in progress, resolve conflicts or run: git merge --abort"
        );

    if (!repo.getRefTable().hasBranch(source))
        throw VcsException("branch not found: " + source);

    string currentBranch = repo.getCurrentBranchName();

    if (source == currentBranch)
        throw VcsException("cannot merge a branch into itself");

    workspace.checkCleanState();

    string ourId = repo.getCurrentCommitId();
    string theirId = repo.getRefTable().getBranchCommitId(source);

    if (theirId.empty())
        throw VcsException("branch has no commits: " + source);

    if (isInHistory(theirId, ourId))
        return UP_TO_DATE;

    string baseId = findCommonAncestor(ourId, theirId);

    Commit* ours = getCommit(ourId);
    Commit* theirs = getCommit(theirId);
    Commit* base = baseId.empty() ? NULL : getCommit(baseId);

    MergeState state(
        source,
        currentBranch,
        ourId,
        theirId,
        baseId
    );

    MyArrayList<string> theirPaths;
    MyArrayList<TrackedFile> theirFiles;

    theirs->getFiles().inorder(theirPaths, theirFiles);

    for (int i = 0; i < theirPaths.size(); i++) {
        TrackedFile* baseFile = (base == NULL)
            ? NULL
            : base->getFiles().search(theirPaths.get(i));

        if (baseFile == NULL) {
            handleChange(
                theirPaths.get(i),
                ChangeType::ADDED,
                "",
                theirFiles.get(i).getFileHash(),
                ours,
                theirId,
                state
            );
        }
        else if (
            baseFile->getFileHash() !=
            theirFiles.get(i).getFileHash()
            ) {
            handleChange(
                theirPaths.get(i),
                ChangeType::MODIFIED,
                baseFile->getFileHash(),
                theirFiles.get(i).getFileHash(),
                ours,
                theirId,
                state
            );
        }
    }

    if (base != NULL) {
        MyArrayList<string> basePaths;
        MyArrayList<TrackedFile> baseFiles;

        base->getFiles().inorder(basePaths, baseFiles);

        for (int i = 0; i < basePaths.size(); i++) {
            if (theirs->getFiles().search(basePaths.get(i)) != NULL)
                continue;

            handleChange(
                basePaths.get(i),
                ChangeType::DELETED,
                baseFiles.get(i).getFileHash(),
                "",
                ours,
                theirId,
                state
            );
        }
    }

    if (!state.isResolved()) {
        for (int i = 0; i < state.getConflicts().size(); i++) {
            conflictPaths.add(
                state.getConflicts().get(i).getFilePath()
            );
        }

        repo.startMerge(state);
        storage.save(repo);

        return CONFLICTS;
    }

    if (repo.getStaging().isEmpty())
        return UP_TO_DATE;

    commitService.createStagedCommit(
        "Merge branch '" + source + "' into '" + currentBranch + "'"
    );

    return MERGED;
}

void MergeService::abort() {
    workspace.checkRepositoryExists();

    if (!repo.isMerging())
        throw VcsException("no merge in progress");

    workspace.restoreToHead();

    repo.endMerge();
    storage.save(repo);
}

bool MergeService::resolve(
    const string& path,
    const string& mode
) {
    workspace.checkRepositoryExists();

    if (!repo.isMerging())
        throw VcsException("no merge in progress");

    if (mode != "ours" && mode != "theirs" && mode != "manual")
        throw VcsException(
            "invalid resolve mode: " + mode +
            " (use ours, theirs or manual)"
        );

    MergeState& state = repo.getMergeState();

    if (!state.hasConflict(path))
        throw VcsException("no conflict for file: " + path);

    Conflict conflict;
    MyArrayList<Conflict>& conflicts = state.getConflicts();

    for (int i = 0; i < conflicts.size(); i++) {
        if (conflicts.get(i).getFilePath() == path) {
            conflict = conflicts.get(i);
            break;
        }
    }

    ChangeType::Type type = conflict.isOursExists()
        ? ChangeType::MODIFIED
        : ChangeType::ADDED;

    if (mode == "ours") {
        if (conflict.isOursExists()) {
            storage.writeWorkingFile(
                path,
                workspace.readCommitContent(
                    repo.getCurrentCommitId(),
                    path
                )
            );
        }
        else {
            storage.deleteWorkingFile(path);
        }
    }
    else if (mode == "theirs") {
        if (conflict.isTheirsExists()) {
            workspace.stageCommitVersion(
                state.getIncomingCommitId(),
                path,
                type
            );
        }
        else {
            workspace.stageDeletion(path);
        }
    }
    else {
        if (!storage.workingFileExists(path)) {
            if (conflict.isOursExists())
                workspace.stageDeletion(path);
        }
        else {
            string content = storage.readWorkingFile(path);

            if (diffEngine.existsConflict(content))
                throw VcsException(
                    "conflict markers are still present in: " + path
                );

            storage.writeStagedFile(path, content);

            repo.getStaging().add(
                StagedFile(
                    path,
                    ChangeType(type),
                    Hasher::hashBlob(content)
                )
            );
        }
    }

    state.removeConflict(path);

    if (!state.isResolved()) {
        storage.save(repo);
        return false;
    }

    string message =
        "Merge branch '" + state.getIncomingBranch() +
        "' into '" + state.getCurrentBranch() + "'";

    commitService.createStagedCommit(message);

    repo.endMerge();
    storage.save(repo);

    return true;
}

string MergeService::revert(const string& commitId) {
    workspace.checkRepositoryExists();

    if (!repo.getConfig().isRegistered())
        throw VcsException("user is not registered, run: git register");

    if (repo.isHeadDetached())
        throw VcsException("cannot revert in detached HEAD");

    if (repo.isMerging())
        throw VcsException("merge in progress, resolve conflicts first");

    workspace.checkCleanState();

    Commit* target = getCommit(commitId);
    string parentId = target->getParentHash();

    Commit* parent = parentId.empty()
        ? NULL
        : getCommit(parentId);

    Commit* ours = getCommit(repo.getCurrentCommitId());

    MergeState state(
        "",
        repo.getCurrentBranchName(),
        ours->getCommitHash(),
        parentId,
        commitId
    );

    MyArrayList<string> parentPaths;
    MyArrayList<TrackedFile> parentFiles;

    if (parent != NULL)
        parent->getFiles().inorder(parentPaths, parentFiles);

    for (int i = 0; i < parentPaths.size(); i++) {
        TrackedFile* targetFile =
            target->getFiles().search(parentPaths.get(i));

        if (targetFile == NULL) {
            handleChange(
                parentPaths.get(i),
                ChangeType::ADDED,
                "",
                parentFiles.get(i).getFileHash(),
                ours,
                parentId,
                state
            );
        }
        else if (
            targetFile->getFileHash() !=
            parentFiles.get(i).getFileHash()
            ) {
            handleChange(
                parentPaths.get(i),
                ChangeType::MODIFIED,
                targetFile->getFileHash(),
                parentFiles.get(i).getFileHash(),
                ours,
                parentId,
                state
            );
        }
    }

    MyArrayList<string> targetPaths;
    MyArrayList<TrackedFile> targetFiles;

    target->getFiles().inorder(targetPaths, targetFiles);

    for (int i = 0; i < targetPaths.size(); i++) {
        if (
            parent != NULL &&
            parent->getFiles().search(targetPaths.get(i)) != NULL
            ) {
            continue;
        }

        handleChange(
            targetPaths.get(i),
            ChangeType::DELETED,
            targetFiles.get(i).getFileHash(),
            "",
            ours,
            parentId,
            state
        );
    }

    if (!state.isResolved()) {
        string paths = "";

        for (int i = 0; i < state.getConflicts().size(); i++) {
            if (i > 0)
                paths += ", ";

            paths += state.getConflicts().get(i).getFilePath();
        }

        workspace.restoreToHead();

        for (int i = 0; i < state.getConflicts().size(); i++) {
            const string path = state.getConflicts().get(i).getFilePath();

            if (ours->getFiles().search(path) == NULL)
                storage.deleteWorkingFile(path);
        }

        storage.save(repo);

        throw VcsException(
            "revert would cause conflicts in: " +
            paths + " (nothing was changed)"
        );
    }

    if (repo.getStaging().isEmpty())
        throw VcsException(
            "nothing to revert, the changes of this commit are not present"
        );

    return commitService.createStagedCommit(
        "Revert \"" + target->getMessage() + "\""
    );
}

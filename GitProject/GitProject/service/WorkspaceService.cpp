
#include "WorkspaceService.h"
#include "../exception/VcsException.h"
#include "../algorithms/Hasher.h"
#include "../datastructers/MyHashMap.h"

WorkspaceService::WorkspaceService(Repository& repo, RepositoryStorage& storage)
    : repo(repo), storage(storage) {
}

Commit* WorkspaceService::headCommit() {
    string commitId = repo.getCurrentCommitId();

    if (commitId.empty())
        return NULL;

    return repo.getCommits().search(commitId);
}

TrackedFile* WorkspaceService::findInHead(const string& path) {
    Commit* head = headCommit();

    if (head == NULL)
        return NULL;

    return head->getFiles().search(path);
}

bool WorkspaceService::matchesPath(const string& target, const string& filePath) {
    if (target == ".")
        return true;

    if (filePath == target)
        return true;

    return filePath.size() > target.size()
        && filePath.compare(0, target.size(), target) == 0
        && filePath[target.size()] == '/';
}

void WorkspaceService::checkRepositoryExists() {
    if (!storage.repositoryExists())
        throw VcsException("repository does not exist");
}

string WorkspaceService::readCommitContent(const string& commitId, const string& path) {
    Commit* commit = repo.getCommits().search(commitId);

    if (commit == NULL)
        throw VcsException("commit not found: " + commitId);

    TrackedFile* tracked = commit->getFiles().search(path);

    if (tracked == NULL)
        throw VcsException("file is not in commit: " + path);

    string sourceId = (tracked->getStorageType() == PHYSICAL)
        ? commitId
        : tracked->getSourceCommitId();

    return storage.readCommitFile(sourceId, path);
}

void WorkspaceService::writeCommitFiles(const string& commitId, Commit* commit) {
    MyArrayList<string> keys;
    MyArrayList<TrackedFile> values;

    commit->getFiles().inorder(keys, values);

    for (int i = 0; i < keys.size(); i++)
        storage.writeWorkingFile(keys.get(i), readCommitContent(commitId, keys.get(i)));
}

void WorkspaceService::add(const string& path) {
    checkRepositoryExists();

    if (path.empty())
        throw VcsException("path must not be empty");

    bool found = false;

    MyArrayList<string> workingFiles;
    storage.listWorkingFiles(workingFiles);

    for (int i = 0; i < workingFiles.size(); i++) {
        string file = workingFiles.get(i);

        if (!matchesPath(path, file))
            continue;

        found = true;

        string content = storage.readWorkingFile(file);
        TrackedFile* tracked = findInHead(file);

        if (tracked != NULL &&
            !Hasher::isContentChanged(content, tracked->getFileHash())) {

            if (repo.getStaging().remove(file))
                storage.deleteStagedFile(file);

            continue;
        }

        ChangeType type(
            tracked == NULL ? ChangeType::ADDED : ChangeType::MODIFIED
        );

        storage.writeStagedFile(file, content);

        repo.getStaging().add(
            StagedFile(file, type, Hasher::hashBlob(content))
        );
    }

    Commit* head = headCommit();

    if (head != NULL) {
        MyArrayList<string> keys;
        MyArrayList<TrackedFile> values;

        head->getFiles().inorder(keys, values);

        for (int i = 0; i < keys.size(); i++) {
            if (!matchesPath(path, keys.get(i)))
                continue;

            if (storage.workingFileExists(keys.get(i)))
                continue;

            found = true;

            repo.getStaging().add(
                StagedFile(
                    keys.get(i),
                    ChangeType(ChangeType::DELETED),
                    values.get(i).getFileHash()
                )
            );
        }
    }

    if (!found)
        throw VcsException("path did not match any file: " + path);

    storage.save(repo);
}

void WorkspaceService::remove(const string& path) {
    checkRepositoryExists();

    TrackedFile* tracked = findInHead(path);
    StagedFile* staged = repo.getStaging().search(path);

    if (tracked == NULL && staged == NULL)
        throw VcsException("file is not tracked: " + path);

    if (storage.workingFileExists(path))
        storage.deleteWorkingFile(path);

    if (tracked != NULL) {
        repo.getStaging().add(
            StagedFile(
                path,
                ChangeType(ChangeType::DELETED),
                tracked->getFileHash()
            )
        );
    }
    else {
        repo.getStaging().remove(path);
        storage.deleteStagedFile(path);
    }

    storage.save(repo);
}

void WorkspaceService::listFiles(MyArrayList<string>& result) {
    checkRepositoryExists();

    Commit* head = headCommit();

    if (head != NULL) {
        MyArrayList<string> keys;
        MyArrayList<TrackedFile> values;

        head->getFiles().inorder(keys, values);

        for (int i = 0; i < keys.size(); i++) {
            StagedFile* staged = repo.getStaging().search(keys.get(i));

            if (staged != NULL && staged->isDeleted())
                continue;

            result.add(keys.get(i));
        }
    }

    MyArrayList<string> stagedKeys;
    MyArrayList<StagedFile> stagedValues;

    repo.getStaging().getAll(stagedKeys, stagedValues);

    for (int i = 0; i < stagedKeys.size(); i++) {
        if (stagedValues.get(i).isDeleted())
            continue;

        if (findInHead(stagedKeys.get(i)) != NULL)
            continue;

        result.add(stagedKeys.get(i));
    }

    result.sort();
}

void WorkspaceService::restore(const string& path, bool stagedOnly) {
    checkRepositoryExists();

    StagedFile* staged = repo.getStaging().search(path);

    if (stagedOnly) {
        if (staged == NULL)
            throw VcsException("file is not staged: " + path);

        repo.getStaging().remove(path);
        storage.deleteStagedFile(path);

        storage.save(repo);
        return;
    }

    if (staged != NULL) {
        if (staged->isDeleted())
            storage.deleteWorkingFile(path);
        else
            storage.writeWorkingFile(path, storage.readStagedFile(path));

        return;
    }

    storage.writeWorkingFile(
        path,
        readCommitContent(repo.getCurrentCommitId(), path)
    );
}

void WorkspaceService::status(StatusReport& report) {
    checkRepositoryExists();

    report.detached = repo.isHeadDetached();
    report.headCommitId = repo.getCurrentCommitId();
    report.currentBranch = repo.getCurrentBranchName();
    report.merging = repo.isMerging();

    MyArrayList<string> stagedKeys;
    MyArrayList<StagedFile> allStaged;
    repo.getStaging().getAll(stagedKeys, allStaged);


    for (int i = 0; i < allStaged.size(); i++) {
        TrackedFile* headFile = findInHead(allStaged.get(i).getRelativePath());
        if (allStaged.get(i).isDeleted()) {
            if (headFile == NULL) continue;
        }
        else if (headFile != NULL &&
            headFile->getFileHash() == allStaged.get(i).getFileHash()) {
            continue;
        }
        report.staged.add(allStaged.get(i));
    }


    MyHashMap<string> refHashes;

    for (int i = 0; i < report.staged.size(); i++) {
        StagedFile& stagedFile = report.staged.get(i);

        if (!stagedFile.isDeleted())
            refHashes.insert(
                stagedFile.getRelativePath(),
                stagedFile.getFileHash()
            );
    }

    Commit* head = headCommit();

    if (head != NULL) {
        MyArrayList<string> keys;
        MyArrayList<TrackedFile> values;

        head->getFiles().inorder(keys, values);

        for (int i = 0; i < keys.size(); i++) {
            if (repo.getStaging().search(keys.get(i)) == NULL)
                refHashes.insert(keys.get(i), values.get(i).getFileHash());
        }
    }

    MyArrayList<string> workingFiles;
    storage.listWorkingFiles(workingFiles);

    for (int i = 0; i < workingFiles.size(); i++) {
        string file = workingFiles.get(i);
        string* refHash = refHashes.search(file);

        if (refHash == NULL)
            report.untracked.add(file);
        else if (Hasher::isContentChanged(
            storage.readWorkingFile(file), *refHash))
            report.modified.add(file);
    }

    MyArrayList<string> refPaths;
    refHashes.getKeys(refPaths);
    refPaths.sort();

    for (int i = 0; i < refPaths.size(); i++) {
        if (!storage.workingFileExists(refPaths.get(i)))
            report.deleted.add(refPaths.get(i));
    }
}

bool WorkspaceService::isClean() {
    StatusReport report;
    status(report);

    return report.staged.isEmpty() &&
        report.modified.isEmpty() &&
        report.deleted.isEmpty() &&
        report.untracked.isEmpty();
}

void WorkspaceService::checkCleanState() {
    if (!isClean())
        throw VcsException("working area or staging area is not clean");
}

void WorkspaceService::checkoutFiles(
    const string& fromCommitId,
    const string& toCommitId
) {
    checkRepositoryExists();

    Commit* from = NULL;
    Commit* to = NULL;

    if (!fromCommitId.empty()) {
        from = repo.getCommits().search(fromCommitId);

        if (from == NULL)
            throw VcsException("source commit not found: " + fromCommitId);
    }

    if (!toCommitId.empty()) {
        to = repo.getCommits().search(toCommitId);

        if (to == NULL)
            throw VcsException("target commit not found: " + toCommitId);
    }

    if (from != NULL) {
        MyArrayList<string> keys;
        MyArrayList<TrackedFile> values;

        from->getFiles().inorder(keys, values);

        for (int i = 0; i < keys.size(); i++) {
            if (to == NULL || to->getFiles().search(keys.get(i)) == NULL)
                storage.deleteWorkingFile(keys.get(i));
        }
    }

    if (to != NULL)
        writeCommitFiles(toCommitId, to);
}

void WorkspaceService::restoreToHead() {
    Commit* head = headCommit();

    MyArrayList<string> keys;
    MyArrayList<StagedFile> values;

    repo.getStaging().getAll(keys, values);

    for (int i = 0; i < keys.size(); i++) {
        if (head == NULL || head->getFiles().search(keys.get(i)) == NULL)
            storage.deleteWorkingFile(keys.get(i));
    }

    MyArrayList<Conflict>& conflicts = repo.getMergeState().getConflicts();

    for (int i = 0; i < conflicts.size(); i++) {
        const string& path = conflicts.get(i).getFilePath();

        if (head == NULL || head->getFiles().search(path) == NULL)
            storage.deleteWorkingFile(path);
    }

    if (head != NULL)
        writeCommitFiles(repo.getCurrentCommitId(), head);

    repo.getStaging().clear();
    storage.clearStagedFiles();
}

void WorkspaceService::stageDeletion(const string& path) {
    TrackedFile* tracked = findInHead(path);

    if (tracked == NULL)
        throw VcsException("file is not tracked: " + path);

    if (storage.workingFileExists(path))
        storage.deleteWorkingFile(path);

    repo.getStaging().add(
        StagedFile(
            path,
            ChangeType(ChangeType::DELETED),
            tracked->getFileHash()
        )
    );
}

void WorkspaceService::stageCommitVersion(
    const string& commitId,
    const string& path,
    ChangeType::Type type
) {
    string content = readCommitContent(commitId, path);

    TrackedFile* tracked =
        repo.getCommits().search(commitId)->getFiles().search(path);

    storage.writeWorkingFile(path, content);
    storage.writeStagedFile(path, content);

    repo.getStaging().add(
        StagedFile(path, ChangeType(type), tracked->getFileHash())
    );
}

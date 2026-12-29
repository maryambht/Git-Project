
#include "RemoteService.h"
#include "../exception/VcsException.h"
#include "../storage/FileManager.h"

RemoteService::RemoteService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace
) : repo(repo), storage(storage), workspace(workspace) {
}

string RemoteService::getRemotePath() {
    if (!repo.getConfig().hasRemote())
        throw VcsException("No remote has been configured");

    return repo.getConfig().getRemotePath();
}

bool RemoteService::isAncestor(
    Repository& sourceRepo,
    const string& ancestorId,
    const string& descendantId
) {
    if (ancestorId.empty())
        return true;

    string currentId = descendantId;

    while (!currentId.empty()) {
        if (currentId == ancestorId)
            return true;

        Commit* current = sourceRepo.getCommits().search(currentId);

        if (current == NULL)
            return false;

        currentId = current->getParentHash();
    }

    return false;
}

void RemoteService::push(const string& branchName) {
    workspace.checkRepositoryExists();

    if (!repo.getRefTable().hasBranch(branchName))
        throw VcsException("branch not found: " + branchName);

    if (repo.isMerging())
        throw VcsException("Cannot push while merge is in progress");

    string localTip =
        repo.getRefTable().getBranchCommitId(branchName);

    if (localTip.empty())
        throw VcsException("Branch has no commits");

    string path = getRemotePath();

    isRemoteExists(path);

    Repository remoteRepo;
    storage.loadRemote(path, remoteRepo);

    string remoteTip =
        remoteRepo.getRefTable().getBranchCommitId(branchName);

    if (!remoteTip.empty() &&
        !isAncestor(repo, remoteTip, localTip)) {
        throw VcsException(
            "Push rejected: remote history is not an ancestor of local history"
        );
    }

    BranchTree::BranchNode* localBranch =
        repo.getBranchTree().findBranch(branchName);

    if (localBranch == NULL)
        throw VcsException("Local branch was not found");

    BranchTree::BranchNode* remoteBranch =
        remoteRepo.getBranchTree().findBranch(branchName);

    if (remoteBranch == NULL) {
        if (localBranch->parent == NULL)
            throw VcsException(
                "Remote root branch does not match local root branch"
            );

        BranchTree::BranchNode* remoteParent =
            remoteRepo.getBranchTree().findBranch(
                localBranch->parent->name
            );

        if (remoteParent == NULL)
            throw VcsException("Parent branch does not exist in remote");

        remoteBranch = remoteRepo.getBranchTree().createBranch(
            branchName,
            localBranch->parent->name,
            localBranch->forkCommitId
        );
    }

    MyArrayList<string> commitsToCopy;

    string currentId = localTip;

    while (currentId != remoteTip && !currentId.empty()) {
        Commit* current = repo.getCommits().search(currentId);

        if (current == NULL)
            throw VcsException("Local commit not found: " + currentId);

        if (remoteRepo.getCommits().search(currentId) == NULL)
            commitsToCopy.add(currentId);

        currentId = current->getParentHash();
    }

    if (currentId != remoteTip)
        throw VcsException("Cannot find remote HEAD in local history");

    int i = commitsToCopy.size() - 1;

    while (i >= 0) {
        string commitId = commitsToCopy.get(i);

        Commit* current = repo.getCommits().search(commitId);

        remoteRepo.getCommits().insert(commitId, *current);

        storage.copyCommitToRemote(path, commitId);

        i--;
    }

    LinkedListNode<string>* currentCommit =
        localBranch->commits.getHead();

    while (currentCommit != NULL) {
        string commitId = currentCommit->value;

        if (remoteBranch->commits.search(commitId) == NULL)
            remoteBranch->commits.insert(commitId);

        currentCommit = currentCommit->next;
    }

    remoteRepo.getRefTable().setBranchCommitId(
        branchName,
        localTip
    );

    storage.saveRemote(path, remoteRepo);
}

void RemoteService::pull(const string& branchName) {
    workspace.checkRepositoryExists();

    // pull is fast-forward only and never creates a commit, so it does not
    // need a registered user (a cloned repository has no user by default).
    if (repo.isMerging())
        throw VcsException("merge in progress, resolve conflicts first");

    workspace.checkCleanState();

    string path = getRemotePath();

    if (!storage.remoteExists(path))
        throw VcsException("Remote repository does not exist");

    Repository remoteRepo;
    storage.loadRemote(path, remoteRepo);



    BranchTree::BranchNode* remoteBranch =
        remoteRepo.getBranchTree().findBranch(branchName);

    if (remoteBranch == NULL)
        throw VcsException("Remote branch was not found");

    string remoteTip =
        remoteRepo.getRefTable().getBranchCommitId(branchName);

    if (remoteTip.empty())
        throw VcsException("Remote branch has no commits");



    BranchTree::BranchNode* localBranch =
        repo.getBranchTree().findBranch(branchName);

    string localTip;

    if (localBranch == NULL) {
        if (remoteBranch->parent == NULL ||
            repo.getBranchTree().findBranch(
                remoteBranch->parent->name
            ) == NULL) {
            throw VcsException(
                "Parent branch does not exist locally, pull it first"
            );
        }

        localBranch = repo.getBranchTree().createBranch(
            branchName,
            remoteBranch->parent->name,
            remoteBranch->forkCommitId
        );

        localTip =
            repo.getRefTable().getBranchCommitId(branchName);
    }
    else {
        localTip =
            repo.getRefTable().getBranchCommitId(branchName);
    }

    string oldTip = localTip;



    if (!isAncestor(remoteRepo, localTip, remoteTip))
        throw VcsException(
            "Pull rejected: local history is not an ancestor of remote history"
        );



    MyArrayList<string> commitsToCopy;

    string currentId = remoteTip;

    while (currentId != localTip && !currentId.empty()) {
        Commit* current =
            remoteRepo.getCommits().search(currentId);

        if (current == NULL)
            throw VcsException("Remote commit not found: " + currentId);

        if (repo.getCommits().search(currentId) == NULL)
            commitsToCopy.add(currentId);

        currentId = current->getParentHash();
    }

    if (currentId != localTip)
        throw VcsException(
            "Cannot find local HEAD in remote history"
        );


    int i = commitsToCopy.size() - 1;

    while (i >= 0) {
        string commitId = commitsToCopy.get(i);

        Commit* current =
            remoteRepo.getCommits().search(commitId);

        repo.getCommits().insert(commitId, *current);
        repo.sayCommitAdded(*current);


        storage.copyCommitFromRemote(path, commitId);

        i--;
    }



    LinkedListNode<string>* currentCommit =
        remoteBranch->commits.getHead();

    while (currentCommit != NULL) {
        string commitId = currentCommit->value;

        if (localBranch->commits.search(commitId) == NULL)
            localBranch->commits.insert(commitId);

        currentCommit = currentCommit->next;
    }


    if (remoteTip != oldTip)
        repo.recordUndo(branchName, oldTip);


    repo.getRefTable().setBranchCommitId(
        branchName,
        remoteTip
    );


    repo.sayBranchAdded(branchName);

    storage.save(repo);



    if (!repo.isHeadDetached() &&
        repo.getCurrentBranchName() == branchName) {

        workspace.checkoutFiles(oldTip, remoteTip);
    }
}

void RemoteService::isRemoteExists(const string& path) {
    if (storage.remoteExists(path))
        return;

    if (!storage.isDirectoryEmptyOrMissing(path))
        throw VcsException("Remote directory is not empty");

    storage.createRemoteLayout(path);

    Repository empty;

    empty.setHeadBranch("main");
    empty.getRefTable().setBranchCommitId("main", "");

    storage.saveRemote(path, empty);
}

void RemoteService::clone(const string& remotePath, const string& localPath) {
    if (remotePath.empty() || localPath.empty())
        throw VcsException("remote path and local path must not be empty");

    if (!storage.remoteExists(remotePath))
        throw VcsException("Remote repository does not exist: " + remotePath);

    if (!storage.isDirectoryEmptyOrMissing(localPath))
        throw VcsException("destination path already exists and is not empty: " + localPath);

    storage.copyRepository(remotePath, localPath);


    FileManager localStorage(localPath);
    Repository localRepo;

    localStorage.load(localRepo);

    localRepo.getConfig().setRemote(remotePath);
    localRepo.getStaging().clear();
    localStorage.clearStagedFiles();

    if (localRepo.isMerging())
        localRepo.endMerge();

    if (localRepo.isHeadDetached() && localRepo.getRefTable().hasBranch("main"))
        localRepo.setHeadBranch("main");

    string headCommitId = localRepo.getCurrentCommitId();

    if (!headCommitId.empty()) {
        WorkspaceService localWorkspace(localRepo, localStorage);
        localWorkspace.checkoutFiles("", headCommitId);
    }

    localStorage.save(localRepo);
}


#include "RemoteService.h"
#include "../exception/VcsException.h"

RemoteService::RemoteService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace
) : repo(repo), storage(storage), workspace(workspace) {
}

string RemoteService::getRemotePath() {
    if (!repo.getConfig().hasRemote())
        throw VcsException("No remote has been configured");

    string path = repo.getConfig().getRemotePath();

    if (!storage.remoteExists(path))
        throw VcsException("Remote repository does not exist");

    return path;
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

void RemoteService::createRemote(const string& path) {
    workspace.checkRepositoryExists();

    if (path.empty())
        throw VcsException("Remote path cannot be empty");

    if (repo.getConfig().hasRemote())
        throw VcsException("A remote is already configured");

    if (storage.remoteExists(path))
        throw VcsException("Remote repository already exists");

    storage.createRemoteLayout(path);

    Repository remoteRepo;

    remoteRepo.getRefTable().setBranchCommitId("main", "");

    storage.saveRemote(path, remoteRepo);

    repo.getConfig().setRemote(path);

    storage.save(repo);
}

void RemoteService::removeRemote() {
    workspace.checkRepositoryExists();

    if (!repo.getConfig().hasRemote())
        throw VcsException("No remote has been configured");

    repo.getConfig().setRemote("");

    storage.save(repo);
}

void RemoteService::push() {
    workspace.checkRepositoryExists();

    if (repo.isHeadDetached())
        throw VcsException("Cannot push from detached HEAD");

    if (repo.isMerging())
        throw VcsException("Cannot push while merge is in progress");

    if (!repo.hasCommits())
        throw VcsException("No commits to push");

    string path = getRemotePath();

    string branchName = repo.getCurrentBranchName();
    string localTip = repo.getRefTable().getBranchCommitId(branchName);

    if (localTip.empty())
        throw VcsException("Current branch has no commits");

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
            throw VcsException("Remote root branch does not match local root branch");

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

void RemoteService::pull() {
    workspace.checkRepositoryExists();

    if (repo.isHeadDetached())
        throw VcsException("Cannot pull from detached HEAD");

    if (repo.isMerging())
        throw VcsException("Cannot pull while merge is in progress");

    workspace.checkCleanState();

    string path = getRemotePath();
    string branchName = repo.getCurrentBranchName();

    Repository remoteRepo;
    storage.loadRemote(path, remoteRepo);

    string localTip =
        repo.getRefTable().getBranchCommitId(branchName);

    string remoteTip =
        remoteRepo.getRefTable().getBranchCommitId(branchName);

    if (remoteTip.empty())
        throw VcsException("Remote branch has no commits");

    if (!isAncestor(remoteRepo, localTip, remoteTip)) {
        throw VcsException(
            "Pull rejected: local and remote histories have diverged"
        );
    }

    BranchTree::BranchNode* localBranch =
        repo.getBranchTree().findBranch(branchName);

    if (localBranch == NULL)
        throw VcsException("Local branch was not found");

    BranchTree::BranchNode* remoteBranch =
        remoteRepo.getBranchTree().findBranch(branchName);

    if (remoteBranch == NULL)
        throw VcsException("Remote branch was not found");

    MyArrayList<string> commitsToCopy;

    string currentId = remoteTip;

    while (currentId != localTip && !currentId.empty()) {
        Commit* current = remoteRepo.getCommits().search(currentId);

        if (current == NULL)
            throw VcsException("Remote commit not found: " + currentId);

        if (repo.getCommits().search(currentId) == NULL)
            commitsToCopy.add(currentId);

        currentId = current->getParentHash();
    }

    if (currentId != localTip)
        throw VcsException("Cannot find local HEAD in remote history");

    int i = commitsToCopy.size() - 1;

    while (i >= 0) {
        string commitId = commitsToCopy.get(i);

        Commit* current = remoteRepo.getCommits().search(commitId);

        storage.copyCommitFromRemote(path, commitId);

        repo.getCommits().insert(commitId, *current);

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

    repo.getRefTable().setBranchCommitId(
        branchName,
        remoteTip
    );

    storage.save(repo);

    workspace.restoreWorkingTree(remoteTip);
}

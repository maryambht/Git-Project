
#include "BranchService.h"
#include "../exception/VcsException.h"

BranchService::BranchService(Repository& repo, RepositoryStorage& storage,
    WorkspaceService& workspace)
    : repo(repo), storage(storage), workspace(workspace) {
}

bool BranchService::isValidBranchName(const string& name) {
    if (name.empty())
        return false;

    for (size_t i = 0; i < name.size(); i++) {
        char c = name[i];

        bool valid = (c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_';

        if (!valid)
            return false;
    }

    return true;
}

void BranchService::createBranch(const string& name) {
    workspace.checkRepositoryExists();

    if (!repo.hasCommits())
        throw VcsException("No commits yet");

    if (repo.isHeadDetached())
        throw VcsException("cannot create a branch in detached HEAD");

    if (!isValidBranchName(name))
        throw VcsException("invalid branch name: " + name);

    if (repo.getRefTable().hasBranch(name))
        throw VcsException("branch already exists: " + name);

    string tip = repo.getCurrentCommitId();

    repo.getBranchTree().createBranch(name, repo.getCurrentBranchName(), tip);

    repo.getRefTable().setBranchCommitId(name, tip);

    storage.save(repo);
}

void BranchService::listBranches(MyArrayList<string>& lines) {
    workspace.checkRepositoryExists();

    MyArrayList<BranchTree::BranchNode*> nodes;
    repo.getBranchTree().getAllBranches(nodes);

    string current = repo.getCurrentBranchName();

    for (int i = 0; i < nodes.size(); i++) {
        string name = nodes.get(i)->name;

        lines.add((name == current ? "* " : "  ") + name);
    }
}

void BranchService::checkoutBranch(const string& target) {
    workspace.checkRepositoryExists();

    if (!repo.hasCommits())
        throw VcsException("No commits yet");

    if (repo.isMerging())
        throw VcsException("merge in progress, resolve conflicts first");

    workspace.checkCleanState();

    bool isBranch = repo.getRefTable().hasBranch(target);

    if (isBranch && !repo.isHeadDetached() &&
        target == repo.getCurrentBranchName())
        throw VcsException("already on branch: " + target);

    string targetCommitId;

    if (isBranch) {
        targetCommitId = repo.getRefTable().getBranchCommitId(target);
    }
    else {
        if (repo.getCommits().search(target) == NULL)
            throw VcsException("no such branch or commit: " + target);

        targetCommitId = target;
    }

    workspace.checkoutFiles(
        repo.getCurrentCommitId(), targetCommitId
    );

    if (isBranch)
        repo.setHeadBranch(target);
    else
        repo.setHeadDetached(targetCommitId);

    storage.save(repo);
}

bool BranchService::hasBranch(const string& name) {
    workspace.checkRepositoryExists();

    return repo.getRefTable().hasBranch(name);
}

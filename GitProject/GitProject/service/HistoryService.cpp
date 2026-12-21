
#include "HistoryService.h"
#include "../exception/VcsException.h"

HistoryService::HistoryService(Repository& repo)
    : repo(repo) {
}

Commit* HistoryService::findCommit(const string& commitId) {
    if (commitId.empty())
        return NULL;

    return repo.getCommits().search(commitId);
}

void HistoryService::getCommitHistory(MyArrayList<Commit>& result) {
    result.clear();

    string currentId = repo.getCurrentCommitId();

    while (!currentId.empty()) {
        Commit* current = findCommit(currentId);

        if (current == NULL)
            throw VcsException("commit not found: " + currentId);

        result.add(*current);

        currentId = current->getParentHash();
    }
}

void HistoryService::getBranchHistory(
    const string& branchName,
    MyArrayList<Commit>& result
) {
    result.clear();

    if (!repo.getRefTable().hasBranch(branchName))
        throw VcsException("branch not found: " + branchName);

    string currentId = repo.getRefTable().getBranchCommitId(branchName);

    while (!currentId.empty()) {
        Commit* current = findCommit(currentId);

        if (current == NULL)
            throw VcsException("commit not found: " + currentId);

        result.add(*current);

        currentId = current->getParentHash();
    }
}

bool HistoryService::getCommitInfo(
    const string& commitId,
    Commit& result
) {
    Commit* found = findCommit(commitId);

    if (found == NULL)
        return false;

    result = *found;

    return true;
}

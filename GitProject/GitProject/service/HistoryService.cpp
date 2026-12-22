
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



void HistoryService::getCommitHistory(MyArrayList<Commit*>& result) {
    result.clear();
    if (!repo.hasCommits())
        return;                                  
    if (repo.isHeadDetached()) {                  
        string id = repo.getCurrentCommitId();
        while (!id.empty()) {
            Commit* c = findCommit(id);
            if (c == NULL) throw VcsException("commit not found: " + id);
            result.add(c);
            id = c->getParentHash();
        }
        return;
    }

    MyArrayList<string> ids;                     
    repo.getBranchTree().getBranchHistory(repo.getCurrentBranchName(), ids);
    for (int i = 0; i < ids.size(); i++) {
        Commit* c = findCommit(ids.get(i));
        if (c == NULL) throw VcsException("commit not found: " + ids.get(i));
        result.add(c);
    }
}

Commit* HistoryService::getCommitInfo(const string& commitId) {
    return findCommit(commitId);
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


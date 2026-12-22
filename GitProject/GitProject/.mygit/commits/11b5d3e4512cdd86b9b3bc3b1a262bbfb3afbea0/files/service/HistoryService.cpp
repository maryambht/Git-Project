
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

string HistoryService::toLowerCase(const string& text) {
    string result = text;

    for (int i = 0; i < (int)result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = result[i] - 'A' + 'a';
    }

    return result;
}

string HistoryService::resolveCommitId(const string& idOrPrefix) {
    if (idOrPrefix.empty())
        throw VcsException("commit id must not be empty");

    if (findCommit(idOrPrefix) != NULL)
        return idOrPrefix;

    if (idOrPrefix.size() < 4)
        throw VcsException("commit not found: " + idOrPrefix);

    MyArrayList<Commit*> all;
    repo.getCommits().getAll(all);

    string found = "";

    for (int i = 0; i < all.size(); i++) {
        const string& id = all.get(i)->getCommitHash();

        if (id.compare(0, idOrPrefix.size(), idOrPrefix) != 0)
            continue;

        if (!found.empty())
            throw VcsException("commit id is ambiguous: " + idOrPrefix);

        found = id;
    }

    if (found.empty())
        throw VcsException("commit not found: " + idOrPrefix);

    return found;
}

void HistoryService::searchCommits(
    const string& keyword,
    MyArrayList<Commit*>& result
) {
    result.clear();

    if (keyword.empty())
        throw VcsException("keyword must not be empty");

    string lowerKeyword = toLowerCase(keyword);

    MyArrayList<Commit*> all;
    repo.getCommits().getAll(all);

    for (int i = 0; i < all.size(); i++) {
        if (toLowerCase(all.get(i)->getMessage()).find(lowerKeyword) == string::npos)
            continue;

        // keep the newest commit first
        int position = result.size();

        while (position > 0 &&
            result.get(position - 1)->getTimestamp() < all.get(i)->getTimestamp())
            position--;

        result.add(all.get(i));

        for (int j = result.size() - 1; j > position; j--)
            result.set(j, result.get(j - 1));

        result.set(position, all.get(i));
    }
}

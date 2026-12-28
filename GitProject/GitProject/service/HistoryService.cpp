
#include "HistoryService.h"
#include "../exception/VcsException.h"
#include "../dataStructers/MyPriorityQueue.h"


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

void HistoryService::simpleSearch(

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

namespace {
    struct RankedCommit {
        Commit* commit;
        RankedCommit(Commit* commit = NULL) : commit(commit) {}
        bool operator>(const RankedCommit& other) const {
            if (commit->getTimestamp() != other.commit->getTimestamp())
                return commit->getTimestamp() > other.commit->getTimestamp();
            return commit->getCommitHash() > other.commit->getCommitHash();
        }
    };
}

void HistoryService::splitWords(const string& message, MyArrayList<string>& words) {
    string word = "";
    for (size_t i = 0; i <= message.size(); i++) {
        unsigned char c = i < message.size() ? message[i] : ' ';
        bool isWordChar = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '_' || c >= 128;
        if (isWordChar) word += (char)c;
        else if (!word.empty()) { words.add(word); word = ""; }
    }
}

void HistoryService::buildIndex() {
    MyArrayList<Commit*> all;
    repo.getCommits().getAll(all);
    for (int i = 0; i < all.size(); i++)
        onNewCommit(*all.get(i));

    MyArrayList<string> names;
    repo.getRefTable().getBranchNames(names);
    for (int i = 0; i < names.size(); i++)
        onNewBranch(names.get(i));
}

void HistoryService::onNewCommit(const Commit& commit) {
    const string& id = commit.getCommitHash();
    if (indexedCommits.search(id) != NULL) return;
    indexedCommits.insert(id, true);
    MyArrayList<string> words;
    splitWords(commit.getMessage(), words);
    for (int i = 0; i < words.size(); i++)
        trieWords.insert(words.get(i), id);
}

void HistoryService::onNewBranch(const string& branchName) {
    if (indexedBranches.search(branchName) != NULL) return;
    indexedBranches.insert(branchName, true);
    trieBranches.insert(branchName, branchName);
}

// Fast prefix search with MyTrie only; BST has no prefix operation.
void HistoryService::prefixSearch(const string& prefix,
    MyArrayList<string>& branches, MyArrayList<Commit*>& commits) {
    branches.clear();
    commits.clear();
    if (prefix.empty())
        throw VcsException("prefix must not be empty");

    trieBranches.prefixSearch(prefix, branches);
    branches.sort();

    MyArrayList<string> ids;
    trieWords.prefixSearch(prefix, ids);

    MyHashMap<bool> seen;
    MyPriorityQueue<RankedCommit> queue;
    for (int i = 0; i < ids.size(); i++) {
        if (seen.search(ids.get(i)) != NULL) continue;
        seen.insert(ids.get(i), true);
        Commit* commit = repo.getCommits().search(ids.get(i));
        if (commit != NULL) queue.insert(RankedCommit(commit));
    }
    while (!queue.isEmpty())
        commits.add(queue.removeMax().commit);
}



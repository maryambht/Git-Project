#ifndef HISTORY_SERVICE_H
#define HISTORY_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/Commit.h"
#include "../datastructers/MyArrayList.h"
#include "../dataStructers/MyTrie.h"
#include "../dataStructers/MyHashMap.h"
#include "../core/IChangeListener.h"
#include "ISearchService.h"

using namespace std;

class HistoryService : public IChangeListener, public ISearchService {
private:
    Repository& repo;

    MyTrie<string> trieWords;     // word -> commit ids
    MyTrie<string> trieBranches;  // branch name -> branch name
    MyHashMap<bool> indexedCommits;
    MyHashMap<bool> indexedBranches;

    Commit* findCommit(const string& commitId);
    string toLowerCase(const string& text);

protected:
    virtual void splitWords(const string& message, MyArrayList<string>& words);

public:
    HistoryService(Repository& repo);
    void getCommitHistory(MyArrayList<Commit*>& result);
    Commit* getCommitInfo(const string& commitId);

    void getBranchHistory(
        const string& branchName,
        MyArrayList<Commit>& result
    );

    string resolveCommitId(const string& idOrPrefix);
    void simpleSearch(const string& keyword, MyArrayList<Commit*>& result) override;

    void buildIndex();
    void onNewCommit(const Commit& commit) override;
    void onNewBranch(const string& branchName) override;

    void prefixSearch(const string& prefix, MyArrayList<string>& branches,
        MyArrayList<Commit*>& commits) override;

};

#endif

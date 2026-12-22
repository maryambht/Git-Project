#ifndef HISTORY_SERVICE_H
#define HISTORY_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/Commit.h"
#include "../datastructers/MyArrayList.h"

using namespace std;

class HistoryService {
private:
    Repository& repo;

    Commit* findCommit(const string& commitId);
    string toLowerCase(const string& text);

public:
    HistoryService(Repository& repo);
    void getCommitHistory(MyArrayList<Commit*>& result);
    Commit* getCommitInfo(const string& commitId);

    void getBranchHistory(
        const string& branchName,
        MyArrayList<Commit>& result
    );

    string resolveCommitId(const string& idOrPrefix);
    void searchCommits(const string& keyword, MyArrayList<Commit*>& result);

};

#endif

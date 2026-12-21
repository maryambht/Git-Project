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

public:
    HistoryService(Repository& repo);
    void getCommitHistory(MyArrayList<Commit>& result);

    void getBranchHistory(
        const string& branchName,
        MyArrayList<Commit>& result
    );

    void getBranchHistory(
        const string& branchName,
        MyArrayList<Commit>& result
    );

    bool getCommitInfo(const string& commitId, Commit& result);
};

#endif

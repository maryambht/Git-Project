#ifndef REF_TABLE_H
#define REF_TABLE_H

#include <string>
#include "../dataStructers/MyHashMap.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

class RefTable {
private:
    MyHashMap<string> refs;

public:
    void setBranchCommitId(string branchName, string commitId);
    string getBranchCommitId(string branchName);
    bool hasBranch(string branchName);
    void getBranchNames(MyArrayList<string>& result);
    int size();
};

#endif

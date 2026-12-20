#include "RefTable.h"

void RefTable::setBranchCommitId(string branchName, string commitId) {
    refs.insert(branchName, commitId);
}

string RefTable::getBranchCommitId(string branchName) {
    string* found = refs.search(branchName);
    if (found == NULL)
        return "";
    return *found;
}

bool RefTable::hasBranch(string branchName) {
    return refs.search(branchName) != NULL;
}

void RefTable::getBranchNames(MyArrayList<string>& result) {
    refs.getKeys(result);
}

int RefTable::size() {
    return refs.size();
}
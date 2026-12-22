
#ifndef MERGE_STATE_H
#define MERGE_STATE_H

#include <string>
#include "Conflict.h"
#include "..\dataStructers\MyArrayList.h"
using namespace std;

class MergeState {
private:
    string incomingBranch;
    string currentBranch;
    string currentCommitId;
    string incomingCommitId;
    string mergeBaseCommitId;
    MyArrayList<Conflict> conflicts;
    int findConflict(string filePath);

public:
    MergeState();
    MergeState(string incomingBranch, string currentBranch,
        string currentCommitId, string incomingCommitId, string mergeBaseCommitId);

    string getIncomingBranch();
    string getCurrentBranch();
    string getCurrentCommitId();
    string getIncomingCommitId();
    string getMergeBaseCommitId();
    void addConflict(Conflict conflict);
    bool hasConflict(string filePath);
    bool removeConflict(string filePath);

    MyArrayList<Conflict>& getConflicts();

    int conflictCount();
    bool isResolved();
};

#endif

#ifndef MERGE_STATE_H
#define MERGE_STATE_H

#include <string>
#include "core/Conflict.h"
#include "datastructures/MyArrayList.h"
using namespace std;

class MergeState {
private:
    string incomingBranch;
    string incomingCommitId;
    string mergeBaseCommitId;
    MyArrayList<Conflict> conflicts;

    int findConflict(string filePath);

public:
    MergeState();
    MergeState(string incoming, string incomingId, string baseId);

    string getIncomingBranch();
    string getIncomingCommitId();
    string getMergeBaseCommitId();

    void addConflict(Conflict conflict);
    bool hasConflict(string filePath);
    bool removeConflict(string filePath);
    Conflict& getConflictAt(int index);
    int conflictCount();
    bool isResolved();
};

#endif
#include "core/MergeState.h"

MergeState::MergeState() {
}

MergeState::MergeState(string incoming, string incomingId, string baseId) {
    incomingBranch = incoming;
    incomingCommitId = incomingId;
    mergeBaseCommitId = baseId;
}

int MergeState::findConflict(string filePath) {
    for (int i = 0; i < conflicts.size(); i++) {
        if (conflicts.get(i).getFilePath() == filePath)
            return i;
    }
    return -1;
}

string MergeState::getIncomingBranch() {
    return incomingBranch;
}

string MergeState::getIncomingCommitId() {
    return incomingCommitId;
}

string MergeState::getMergeBaseCommitId() {
    return mergeBaseCommitId;
}

void MergeState::addConflict(Conflict conflict) {
    conflicts.add(conflict);
}

bool MergeState::hasConflict(string filePath) {
    return findConflict(filePath) != -1;
}

bool MergeState::removeConflict(string filePath) {
    int index = findConflict(filePath);
    if (index == -1)
        return false;
    conflicts.removeAt(index);
    return true;
}

Conflict& MergeState::getConflictAt(int index) {
    return conflicts.get(index);
}

int MergeState::conflictCount() {
    return conflicts.size();
}

bool MergeState::isResolved() {
    return conflicts.isEmpty();
}
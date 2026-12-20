#include "MergeState.h"

MergeState::MergeState() {
}

MergeState::MergeState(string incomingBranch, string currentBranch,
    string currentCommitId, string incomingCommitId, string mergeBaseCommitId) {
    this->incomingBranch = incomingBranch;
    this->currentBranch = currentBranch;
    this->currentCommitId = currentCommitId;
    this->incomingCommitId = incomingCommitId;
    this->mergeBaseCommitId = mergeBaseCommitId;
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
    conflicts.remove(index);
    return true;
}

MyArrayList<Conflict>& MergeState::getConflicts() {
    return conflicts;
}

int MergeState::conflictCount() {
    return conflicts.size();
}
string MergeState::getCurrentBranch() { 
    return currentBranch; 
}
string MergeState::getCurrentCommitId() { 
    return currentCommitId; 
}

bool MergeState::isResolved() {
    return conflicts.isEmpty();
}
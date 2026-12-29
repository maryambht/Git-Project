#include "Repository.h"

Repository::Repository() {
    head = "";
    headDetached = false;
    merging = false;
}

BST<Commit>& Repository::getCommits() {
    return commits;
}

BranchTree& Repository::getBranchTree() {
    return branchTree;
}

RefTable& Repository::getRefTable() {
    return refTable;
}

StagingArea& Repository::getStaging() {
    return staging;
}

Config& Repository::getConfig() {
    return config;
}

MergeState& Repository::getMergeState() {
    return mergeState;
}

MyArrayList<PullRequest>& Repository::getPullRequests() {
    return pullRequests;
}

bool Repository::hasCommits() {
    return !commits.isEmpty();
}

bool Repository::isHeadDetached() {
    return headDetached;
}

bool Repository::isMerging() {
    return merging;
}

string Repository::getHead() {
    return head;
}

string Repository::getCurrentBranchName() {
    if (headDetached) {
        return "";
    }

    return head;
}

string Repository::getCurrentCommitId() {
    if (isHeadDetached())
        return head;

    return refTable.getBranchCommitId(head);
}
void Repository::setHeadBranch(string branchName) {
    head = branchName;
    headDetached = false;
}

void Repository::setHeadDetached(string commitId) {
    head = commitId;
    headDetached = true;
}

void Repository::addCommit(Commit commit, string branchName) {

    string commitId = commit.getCommitHash();

    commits.insert(commitId, commit);
    branchTree.addCommit(branchName, commitId);
    refTable.setBranchCommitId(branchName, commitId);


    sayCommitAdded(commit);
}
MyStack<UndoRecord>& Repository::getUndoStack() { return undoStack; }
void Repository::recordUndo(const string& branchName, const string& previousCommitId) {
    if (!branchName.empty()) undoStack.push(UndoRecord(branchName, previousCommitId));
}

void Repository::addChangeListener(IChangeListener* changeListener) {
    changeListeners.add(changeListener);
}

void Repository::sayCommitAdded(const Commit& commit) {
    for (int i = 0; i < changeListeners.size(); i++)
        changeListeners.get(i)->onNewCommit(commit);
}

void Repository::sayBranchAdded(const string& branchName) {
    for (int i = 0; i < changeListeners.size(); i++)
        changeListeners.get(i)->onNewBranch(branchName);



}

void Repository::startMerge(MergeState state) {
    mergeState = state;
    merging = true;
}

void Repository::endMerge() {
    merging = false;
    mergeState = MergeState();
}
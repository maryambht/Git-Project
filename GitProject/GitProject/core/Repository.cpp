#include "Repository.h"

Repository::Repository() {
    head = "";
    bool headDetached = false;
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
    if (headDetached) {
        return head;
    }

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

void Repository::registerCommit(Commit commit, string branchName) {
    commits.insert(commit.getCommitHash(), commit);
    branchTree.addCommit(branchName, commit.getCommitHash()); 
    refTable.setBranchCommitId(branchName, commit.getCommitHash());
}

void Repository::startMerge(MergeState state) {
    mergeState = state;
    merging = true;
}

void Repository::endMerge() {
    merging = false;
    mergeState = MergeState();
}
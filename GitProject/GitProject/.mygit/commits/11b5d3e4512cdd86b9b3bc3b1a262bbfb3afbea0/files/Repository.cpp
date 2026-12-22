#include "Repository.h"

Repository::Repository() {
    head = "";
    isHeadDetached = false;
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
    return isHeadDetached;
}

bool Repository::isMerging() {
    return merging;
}

string Repository::getHead() {
    return head;
}

string Repository::getCurrentBranchName() {
    if (isHeadDetached) {
        return "";
    }

    return head;
}

string Repository::getCurrentCommitId() {
    if (isHeadDetached) {
        return head;
    }

    return refTable.getBranchLastCommit(head);
}

void Repository::setHeadBranch(string branchName) {
    head = branchName;
    isHeadDetached = false;
}

void Repository::setHeadDetached(string commitId) {
    head = commitId;
    isHeadDetached = true;
}

void Repository::registerCommit(Commit commit, string branchName) {
    commits.insert(commit.getCommitHash(), commit);
    refTable.updateBranchLastCommit(branchName, commit.getCommitHash());
}

void Repository::createBranch(string branchName) {
    string currentCommitId = getCurrentCommitId();

    branchTree.addBranch(branchName, getCurrentBranchName(), currentCommitId);
    refTable.addBranch(branchName, currentCommitId);
}

void Repository::startMerge(MergeState state) {
    mergeState = state;
    merging = true;
}

void Repository::endMerge() {
    merging = false;
}
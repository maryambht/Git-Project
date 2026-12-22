#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>
#include "core/Commit.h"
#include "core/StagingArea.h"
#include "core/Config.h"
#include "core/RefTable.h"
#include "core/MergeState.h"
#include "core/PullRequest.h"
#include "datastructures/BST.h"
#include "datastructures/BranchTree.h"
#include "datastructures/MyArrayList.h"
using namespace std;

class Repository {
private:
    BST<Commit> commits;
    BranchTree branchTree;
    RefTable refTable;
    StagingArea staging;
    Config config;
    MergeState mergeState;
    MyArrayList<PullRequest> pullRequests;

    string head;
    bool isHeadDetached;
    bool merging;

    Repository(Repository& other);
    Repository& operator=(Repository& other);

public:
    Repository();

    BST<Commit>& getCommits();
    BranchTree& getBranchTree();
    RefTable& getRefTable();
    StagingArea& getStaging();
    Config& getConfig();
    MergeState& getMergeState();
    MyArrayList<PullRequest>& getPullRequests();

    bool hasCommits();
    bool isHeadDetached();
    bool isMerging();

    string getHead();
    string getCurrentBranchName();
    string getCurrentCommitId();

    void setHeadBranch(string branchName);
    void setHeadDetached(string commitId);

    void registerCommit(Commit commit, string branchName);
    void createBranch(string branchName);
    void startMerge(MergeState state);
    void endMerge();
};

#endif
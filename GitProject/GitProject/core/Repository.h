
#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <string>

#include "Commit.h"
#include "StagingArea.h"
#include "Config.h"
#include "RefTable.h"
#include "MergeState.h"
#include "PullRequest.h"

#include "../dataStructers/BST.h"
#include "../dataStructers/BranchTree.h"
#include "../dataStructers/MyArrayList.h"
#include "IChangeListener.h"

#include "UndoRecord.h"
#include "../dataStructers/MyStack.h"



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
    MyArrayList<IChangeListener*> changeListeners;
    MyStack<UndoRecord> undoStack;



    string head;
    bool headDetached;
    bool merging;

    Repository(const Repository&) = delete;
    Repository& operator=(const Repository&) = delete;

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

    void addChangeListener(IChangeListener* changeListener);
    void sayCommitAdded(const Commit& commit);
    void sayBranchAdded(const string& branchName);

    void addCommit(Commit commit, string branchName);

    MyStack<UndoRecord>& getUndoStack();
    void recordUndo(const string& branchName, const string& previousCommitId);


    void createBranch(string branchName);
    void startMerge(MergeState state);
    void endMerge();
};

#endif
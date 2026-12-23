
#ifndef BRANCH_SERVICE_H
#define BRANCH_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../datastructers/MyArrayList.h"
#include "../storage/RepositoryStorage.h"
#include "WorkspaceService.h"

using namespace std;

class BranchService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;

    bool isValidBranchName(const string& name);

    void generateBranchTree(
        BranchTree::BranchNode* node,
        const string& prefix,
        bool isLast,
        const string& current,
        MyArrayList<string>& lines,
        int& colorIndex
    );

public:
    BranchService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace
    );

    void createBranch(const string& name);
    void listBranches(MyArrayList<string>& lines);
    void checkoutBranch(const string& target);
    bool hasBranch(const string& name);
};

#endif

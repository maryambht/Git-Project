#ifndef BRANCH_TREE_H
#define BRANCH_TREE_H

#include <string>
#include "../exception/VcsException.h"
#include "MyArrayList.h"
#include "MyHashMap.h"
#include "MyLinkedList.h"


using namespace std;

class BranchTree {
public:

    class BranchNode {
    public:
        string name;
        string forkCommitId;
        BranchNode* parent;
        MyArrayList<BranchNode*> children;
        MyLinkedList<string> commits;

        BranchNode(string n, string forkId, BranchNode* p) {
            name = n;
            forkCommitId = forkId;
            parent = p;
        }
    };

private:

    BranchNode* root;
    MyHashMap<BranchNode*> index;


    BranchTree(const BranchTree&);
    BranchTree& operator=(const BranchTree&);

    BranchNode* getBranch(string name) {
        BranchNode* node = findBranch(name);

        if (node == NULL) {
            throw DataStructureException("Branch not found: " + name);
        }

        return node;
    }

    void preorder(BranchNode* node, MyArrayList<BranchNode*>& result) {
        if (node == NULL)
            return;

        result.add(node);

        int i = 0;
        while (i < node->children.size()) {
            preorder(node->children.get(i), result);
            i++;
        }

    }

    void clearSubtree(BranchNode* node) {
        if (node == NULL)
            return;

        int i = 0;
        while (i < node->children.size()) {
            clearSubtree(node->children.get(i));
            i++;
        }
        delete node;
    }

public:

    BranchTree(string rootName = "main") :root(new BranchNode(rootName, "", NULL)) {
        index.insert(rootName, root);
    }

    ~BranchTree() {
        clearSubtree(root);
    }

    BranchNode* createBranch(string name, string parentName, string forkCommitId) {

        if (index.search(name) != NULL)
            throw DataStructureException("Branch already exists: " + name);

        BranchNode* parent = getBranch(parentName);
        BranchNode* node = new BranchNode(name, forkCommitId, parent);

        parent->children.add(node);

        index.insert(name, node);
        return node;
    }

    BranchNode* findBranch(string name) {

        BranchNode** node = index.search(name);

        if (node == NULL)
            return NULL;
        return *node;
    }

    void addCommit(string branchName, string commitId) {
        BranchNode* branch = getBranch(branchName);
        branch->commits.insert(commitId);
    }

    string getBranchTip(string branchName) {
        BranchNode* branch = getBranch(branchName);

        if (branch->commits.isEmpty())
            return branch->forkCommitId;
        return branch->commits.getTail()->value;
    }

    void getBranchHistory(string branchName, MyArrayList<string>& result) {

        BranchNode* branch = getBranch(branchName);

        LinkedListNode<string>* current = branch->commits.getTail();
        while (current != NULL) {
            result.add(current->value);
            current = current->prev;
        }

        string fork = branch->forkCommitId;
        BranchNode* parent = branch->parent;

        while (parent != NULL && !fork.empty()) {

            LinkedListNode<string>* commit = parent->commits.search(fork);

            if (commit != NULL) {
                current = commit;
                while (current != NULL) {
                    result.add(current->value);
                    current = current->prev;
                }
                fork = parent->forkCommitId;
            }

            parent = parent->parent;
        }
    }
    void rebuildBranchCommits(string branchName, MyArrayList<string>& oldestToNewest) {
        BranchNode* branch = getBranch(branchName);
        branch->commits.clear();
        for (int i = 0; i < oldestToNewest.size(); i++)
            branch->commits.insert(oldestToNewest.get(i));
    }


    void getAllBranches(MyArrayList<BranchNode*>& result) {
        preorder(root, result);
    }

    BranchNode* getRoot() {
        return root;
    }

    int size() {
        return index.size();
    }

    bool isEmpty() {
        return root == NULL;
    }
};

#endif

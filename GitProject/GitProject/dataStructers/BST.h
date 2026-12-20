#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "../exception/VcsException.h"
#include "MyArrayList.h"
using namespace std;

template <class T>
class BSTNode {
public:
    string key;
    T value;
    BSTNode* left;
    BSTNode* right;

    BSTNode(string k, T v) {
        key = k;
        value = v;
        left = NULL;
        right = NULL;
    }
};

template <class T>
class BST {
private:
    BSTNode<T>* root;
    int bstSize;

    BST(const BST& other) = delete;
    BST& operator=(const BST& other) = delete;

    BSTNode<T>* insert(BSTNode<T>* node, string key, T value) {
        if (node == NULL) {
            bstSize++;
            return new BSTNode<T>(key, value);
        }
        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        return node;
    }

    BSTNode<T>* remove(BSTNode<T>* node, string key) {
        if (node == NULL)
            return NULL;
        if (key < node->key)
            node->left = remove(node->left, key);
        else if (key > node->key)
            node->right = remove(node->right, key);
        else if (node->left == NULL || node->right == NULL) {
            BSTNode<T>* child = node->left;
            if (child == NULL)
                child = node->right;
            delete node;
            bstSize--;
            return child;
        }
        else {
            BSTNode<T>* successor = node->right;
            while (successor->left != NULL)
                successor = successor->left;
            node->key = successor->key;
            node->value = successor->value;
            node->right = remove(node->right, successor->key);
        }
        return node;
    }

    void inorder(BSTNode<T>* node, MyArrayList<T*>& values) {
        if (node == NULL)
            return;
        inorder(node->left, values);
        values.add(&node->value);
        inorder(node->right, values);
    }

    BSTNode<T>* sortedArrayToBST(MyArrayList<string>& keys, MyArrayList<T>& values, int left, int right) {
        if (left > right)
            return NULL;

        int mid = left + (right - left) / 2;

        BSTNode<T>* node = new BSTNode<T>(keys.get(mid), values.get(mid));
        bstSize++;

        node->left = sortedArrayToBST(keys, values, left, mid - 1);
        node->right = sortedArrayToBST(keys, values, mid + 1, right);

        return node;
    }

    void clear(BSTNode<T>* node) {
        if (node == NULL)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() {
        root = NULL;
        bstSize = 0;
    }

    ~BST() {
        clear(root);
    }

    void insert(string key, T value) {
        root = insert(root, key, value);
    }

    void remove(string key) {
        root = remove(root, key);
    }

    T* search(string key) {
        BSTNode<T>* current = root;
        while (current != NULL) {
            if (key == current->key)
                return &current->value;
            if (key < current->key)
                current = current->left;
            else
                current = current->right;
        }
        return NULL;
    }

    void getAll(MyArrayList<T*>& values) {
        inorder(root, values);
    }

    void sortedArrayToBST(MyArrayList<string>& keys, MyArrayList<T>& values) {
        if (keys.size() != values.size())
            throw DataStructureException("Keys and values size mismatch");

        clear(root);
        root = NULL;
        bstSize = 0;

        root = sortedArrayToBST(keys, values, 0, keys.size() - 1);
    }

    int size() {
        return bstSize;
    }

    bool isEmpty() {
        return bstSize == 0;
    }
};

#endif
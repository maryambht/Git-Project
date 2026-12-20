#ifndef AVL_TREE_H
#define AVL_TREE_H
#include "MyArrayList.h"

#include <string>


using namespace std;

template <typename T>
class AVLTree {
private:

    struct AVLNode {
        string key;
        T value;
        AVLNode* left;
        AVLNode* right;
        int height;

        AVLNode(string key, T value): key(key), value(value), left(NULL), right(NULL), height(1) {}
    };

    AVLNode* root;
    int count;

    AVLTree(const AVLTree&);
    AVLTree& operator=(const AVLTree&);

    int height(AVLNode* node) {
        if (node == NULL)
            return 0;

        return node->height;
    }

    void updateHeight(AVLNode* node) {
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    int getBalance(AVLNode* node) {
        return height(node->left) - height(node->right);
    }

    AVLNode* rotateRight(AVLNode* node) {
        AVLNode* child = node->left;

        node->left = child->right;
        child->right = node;

        updateHeight(node);
        updateHeight(child);

        return child;
    }

    AVLNode* rotateLeft(AVLNode* node) {
        AVLNode* child = node->right;

        node->right = child->left;
        child->left = node;

        updateHeight(node);
        updateHeight(child);

        return child;
    }

    AVLNode* balance(AVLNode* node) {
        updateHeight(node);

        int factor = getBalance(node);
        if (factor > 1) {

            if (getBalance(node->left) < 0)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (factor < -1) {

            if (getBalance(node->right) > 0)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* insertNode(AVLNode* node, string key, T value) {
        if (node == NULL) {
            count++;
            return new AVLNode(key, value);
        }
        if (key < node->key)
            node->left = insertNode(node->left, key, value);

        else if (node->key < key)
            node->right = insertNode(node->right, key, value);

        else {
            node->value = value;
            return node;
        }

        return balance(node);
    }

    AVLNode* findMin(AVLNode* node) {
        while (node->left != NULL)
            node = node->left;

        return node;
    }

    AVLNode* removeNode(AVLNode* node, string key, bool& removed) {
        if (node == NULL)
            return NULL;

        if (key < node->key)
            node->left = removeNode(node->left, key, removed);
        else if (node->key < key)
            node->right = removeNode(node->right, key, removed);

        else {
            removed = true;

            AVLNode* left = node->left;
            AVLNode* right = node->right;

            delete node;
            if (right == NULL)
                return left;

            AVLNode* minNode = findMin(right);
            node = new AVLNode(minNode->key, minNode->value);
            node->left = left;
            node->right = removeNode(right, minNode->key, removed);

            return balance(node);
        }


        return balance(node);
    }

    void destroyTree(AVLNode* node) {
        if (node == NULL)
            return;
        destroyTree(node->left);
        destroyTree(node->right);

        delete node;
    }

    void inorder(AVLNode* node, MyArrayList<string>& keys, MyArrayList<T>& values) {
        if (node == NULL)
            return;

        inorder(node->left, keys, values);

        keys.add(node->key);
        values.add(node->value);

        inorder(node->right, keys, values);
    }

public:

    AVLTree() : root(NULL), count(0) {}

    ~AVLTree() {
        destroyTree(root);
    }

    void insert(string key, T value) {
        root = insertNode(root, key, value);
    }

    bool remove(string key) {
        bool removed = false;

        root = removeNode(root, key, removed);

        if (removed)
            count--;
        return removed;
    }

    T* search(string key) {
        AVLNode* current = root;

        while (current != NULL) {
            if (key < current->key)
                current = current->left;

            else if (current->key < key)
                current = current->right;
            else
                return &current->value;
        }

        return NULL;
    }

    bool hasKey(string key) {
        return search(key) != NULL;
    }

    void inorder(MyArrayList<string>& keys, MyArrayList<T>& values) {
        inorder(root, keys, values);
    }

    void clear() {
        destroyTree(root);

        root = NULL;
        count = 0;
    }

    int size() {
        return count;
    }

    int height() {
        return height(root);
    }

    bool isEmpty() {
        return count == 0;
    }
};

#endif

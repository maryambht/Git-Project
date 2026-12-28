#ifndef MY_TRIE_H
#define MY_TRIE_H

#include <string>
using namespace std;

// prefix tree. The end node of a word keeps its values
template <class T>
class MyTrie {
private:
    // children are a linked list, so any byte (including UTF-8) works
    class Node {
    public:
        char letter;
        Node* firstChild;
        Node* nextSibling;
        MyArrayList<T> values;

        Node(char c) : letter(c), firstChild(NULL), nextSibling(NULL) {}

        // deleting a node also deletes its children and siblings
        ~Node() {
            delete firstChild;
            delete nextSibling;
        }
    };

    Node root;

    // case-insensitive (ASCII) matching
    static string toLower(string text) {
        for (size_t i = 0; i < text.size(); i++)
            if (text[i] >= 'A' && text[i] <= 'Z')
                text[i] = text[i] - 'A' + 'a';

        return text;
    }

    MyTrie(const MyTrie&);
    MyTrie& operator=(const MyTrie&);

    static Node* findChild(Node* node, char letter) {
        Node* child = node->firstChild;

        while (child != NULL && child->letter != letter)
            child = child->nextSibling;

        return child;
    }

    void collect(Node* node, MyArrayList<T>& result) {
        for (int i = 0; i < node->values.size(); i++)
            result.add(node->values.get(i));

        for (Node* child = node->firstChild; child != NULL; child = child->nextSibling)
            collect(child, result);
    }

public:
    MyTrie() : root('\0') {}

    void insert(const string& word, const T& value) {
        if (word.empty())
            return;

        string key = toLower(word);
        Node* node = &root;

        for (size_t i = 0; i < key.size(); i++) {
            char letter = key[i];
            Node* child = findChild(node, letter);

            if (child == NULL) {
                child = new Node(letter);
                child->nextSibling = node->firstChild;
                node->firstChild = child;
            }

            node = child;
        }

        // a word repeated in one message is stored once
        if (node->values.isEmpty() || !(node->values.get(node->values.size() - 1) == value))
            node->values.add(value);
    }

    // may contain duplicates
    void prefixSearch(const string& prefix, MyArrayList<T>& result) {
        string key = toLower(prefix);
        Node* node = &root;

        for (size_t i = 0; node != NULL && i < key.size(); i++)
            node = findChild(node, key[i]);

        if (node != NULL)
            collect(node, result);
    }
};

#endif

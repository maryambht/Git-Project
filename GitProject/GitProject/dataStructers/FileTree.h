#ifndef FILE_TREE_H
#define FILE_TREE_H

#include <string>
#include "MyArrayList.h"

using namespace std;

class FileTree {
public:
    struct FileNode {
        string name;
        string type;
        FileNode* parent;
        MyArrayList<FileNode*> children;

        FileNode(const string& name, string type, FileNode* parent)
            : name(name), type(type), parent(parent) {
        }

        string getType() {
            return type;
        }
    };

private:
    FileNode* root;

    FileTree(const FileTree& other);
    FileTree& operator=(const FileTree& other);

    static bool compareNodes(FileNode* a, FileNode* b) {
        if (a->type != b->type) {
            if (a->type == "folder")
                return true;

            return false;
        }

        return a->name < b->name;
    }

    FileNode* searchChild(FileNode* parent, const string& name) {
        for (int i = 0; i < parent->children.size(); i++) {
            if (parent->children.get(i)->name == name)
                return parent->children.get(i);
        }

        return NULL;
    }

    FileNode* addChild(FileNode* parent, const string& name, string type) {
        FileNode* child = new FileNode(name, type, parent);
        parent->children.add(child);

        int i = parent->children.size() - 1;

        while (i > 0 && compareNodes(parent->children.get(i), parent->children.get(i - 1))) {
            FileNode* previous = parent->children.get(i - 1);
            parent->children.set(i - 1, parent->children.get(i));
            parent->children.set(i, previous);
            i--;
        }

        return child;
    }

    static void split(const string& path, MyArrayList<string>& parts) {
        string current;

        for (int i = 0; i < (int)path.size(); i++) {
            if (path[i] == '/') {
                if (!current.empty())
                    parts.add(current);

                current = "";
            }
            else {
                current += path[i];
            }
        }

        if (!current.empty())
            parts.add(current);
    }

    void clear(FileNode* node) {
        if (node == NULL)
            return;

        for (int i = 0; i < node->children.size(); i++)
            clear(node->children.get(i));

        delete node;
    }

public:
    FileTree() {
        root = new FileNode("", "folder", NULL);
    }

    ~FileTree() {
        clear(root);
    }

    void clear() {
        clear(root);
        root = new FileNode("", "folder", NULL);
    }

    FileNode* getRoot() {
        return root;
    }

    void insert(const string& path, string type) {
        MyArrayList<string> parts;
        split(path, parts);

        FileNode* current = root;

        for (int i = 0; i < parts.size(); i++) {
            string nodeType = "folder";

            if (i == parts.size() - 1)
                nodeType = type;

            FileNode* next = searchChild(current, parts.get(i));

            if (next == NULL)
                next = addChild(current, parts.get(i), nodeType);

            current = next;
        }
    }

    FileNode* find(const string& path) {
        MyArrayList<string> parts;
        split(path, parts);

        FileNode* current = root;

        for (int i = 0; i < parts.size() && current != NULL; i++)
            current = searchChild(current, parts.get(i));

        return current;
    }

    void listChildren(FileNode* node, MyArrayList<string>& names) {
        for (int i = 0; i < node->children.size(); i++) {
            FileNode* child = node->children.get(i);
            string name = child->name;

            if (child->type == "folder")
                name += "/";

            names.add(name);
        }
    }

    void generateTree(FileNode* node, const string& prefix, MyArrayList<string>& lines) {
        for (int i = 0; i < node->children.size(); i++) {
            FileNode* child = node->children.get(i);
            bool isLast = (i == node->children.size() - 1);

            string line = prefix;

            if (isLast)
                line += "`-- ";
            else
                line += "|-- ";

            line += child->name;

            if (child->type == "folder")
                line += "/";

            lines.add(line);

            if (child->type == "folder") {
                string nextPrefix = prefix;

                if (isLast)
                    nextPrefix += "    ";
                else
                    nextPrefix += "|   ";

                generateTree(child, nextPrefix, lines);
            }
        }
    }

    void count(FileNode* node, int& directories, int& files) {
        for (int i = 0; i < node->children.size(); i++) {
            FileNode* child = node->children.get(i);

            if (child->type == "folder") {
                directories++;
                count(child, directories, files);
            }
            else {
                files++;
            }
        }
    }
};

#endif
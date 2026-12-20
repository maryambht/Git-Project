#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include "TrackedFile.h"
#include "../datastructers/AVLTree.h"
#include "../datastructers/MyArrayList.h"
using namespace std;

class Commit {
private:
    string commitHash;
    string parentHash;
    string author;
    long long timestamp;
    string message;
    AVLTree<TrackedFile> files;

    void copyFilesFrom(const Commit& other);

public:
    Commit();
    Commit(const string& commitHash, const string& parentHash, const string& author, long long timestamp, const string& message);
    Commit(const Commit& other);
    Commit& operator=(const Commit& other);

    const string& getCommitHash() const;
    const string& getParentHash() const;
    const string& getAuthor() const;
    long long getTimestamp() const;
    const string& getMessage() const;
    AVLTree<TrackedFile>& getFiles();

    void setCommitHash(const string& commitHash);

    bool isRoot() const;
};

#endif
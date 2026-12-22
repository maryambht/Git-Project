#include "Commit.h"
using namespace std;

Commit::Commit() : timestamp(0) {}

Commit::Commit(const string& commitHash, const string& parentHash, const string& author, long long timestamp, const string& message)
    : commitHash(commitHash), parentHash(parentHash), author(author), timestamp(timestamp), message(message) {
}

Commit::Commit(const Commit& other)
    : commitHash(other.commitHash), parentHash(other.parentHash), author(other.author),
    timestamp(other.timestamp), message(other.message) {
    copyFilesFrom(other);
}

Commit& Commit::operator=(const Commit& other) {
    if (this != &other) {
        commitHash = other.commitHash;
        parentHash = other.parentHash;
        author = other.author;
        timestamp = other.timestamp;
        message = other.message;

        files.clear();
        copyFilesFrom(other);
    }
    return *this;
}

// AVLTree::inorder غیر const است، پس روی نسخه غیر const از other کار می‌کنیم
void Commit::copyFilesFrom(const Commit& other) {
    MyArrayList<string> keys;
    MyArrayList<TrackedFile> values;

    const_cast<Commit&>(other).files.inorder(keys, values);

    for (int i = 0; i < keys.size(); i++)
        files.insert(keys.get(i), values.get(i));
}

const string& Commit::getCommitHash() const {
    return commitHash;
}

const string& Commit::getParentHash() const {
    return parentHash;
}

const string& Commit::getAuthor() const {
    return author;
}

long long Commit::getTimestamp() const {
    return timestamp;
}

const string& Commit::getMessage() const {
    return message;
}

AVLTree<TrackedFile>& Commit::getFiles() {
    return files;
}

void Commit::setCommitHash(const string& commitHash) {
    this->commitHash = commitHash;
}

bool Commit::isRoot() const {
    return parentHash.empty();
}
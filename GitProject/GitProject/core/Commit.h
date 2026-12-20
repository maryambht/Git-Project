#ifndef COMMIT_H
#define COMMIT_H

#include <string>
using namespace std;

class Commit {
private:
    string commitHash;
    string parentHash;
    string author;
    long long timestamp;
    string message;

public:
    Commit(const string& commitHash, const string& parentHash, const string& author, long long timestamp, const string& message);

    const string& getCommitHash() const;
    const string& getParentHash() const;
    const string& getAuthor() const;
    long long getTimestamp() const;
    const string& getMessage() const;

    void setCommitHash(const string& commitHash);

    bool isRoot() const;
};

#endif
#include "Commit.h"
using namespace std;

Commit::Commit(const string& commitHash, const string& parentHash, const string& author,long long timestamp, const string& message)
    : commitHash(commitHash), parentHash(parentHash), author(author), timestamp(timestamp), message(message) {}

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

void Commit::setCommitHash(const string& commitHash) { 
    this->commitHash = commitHash;
}

bool Commit::isRoot() const { 
    return parentHash.empty(); 
}

#ifndef HASHER_H
#define HASHER_H

#include <string>
#include "../core/TrackedFile.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

class Hasher {
private:
    string addHeader(string type, string content);
    string calculateSHA1(string data);

public:
    string hashBlob(string content);
    bool isContentChanged(string content, string previousHash);
    string hashCommit(string parentHash, MyArrayList<TrackedFile>& files, string author, long long timestamp, string message);
};

#endif

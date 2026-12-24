
#ifndef HASHER_H
#define HASHER_H

#include <string>
#include "../core/TrackedFile.h"
#include "../dataStructers/MyArrayList.h"
#include "../core/Chunk.h"
using namespace std;

class Hasher {
private:
    static string addHeader(string type, string content);
    static string calculateSHA1(string data);

public:
    static string hashBlob(string content);
    static bool isContentChanged(string content, string previousHash);
    static string hashCommit(string parentHash, MyArrayList<TrackedFile>& files,
        string author, long long timestamp, string message);

    static void hashChunks(const string& content, MyArrayList<Chunk>& chunks);
};

#endif

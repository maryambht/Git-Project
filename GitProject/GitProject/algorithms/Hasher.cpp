#include "Hasher.h"
#include <openssl/evp.h>
#include "../exception/VcsException.h"

string Hasher::addHeader(string type, string content) {
    return type + " " + to_string(content.size()) + '\0' + content;
}

string Hasher::calculateSHA1(string data) {
    EVP_MD_CTX* hashContext = EVP_MD_CTX_new();

    if (hashContext == NULL)
        throw VcsException("Failed to create SHA-1 context");

    unsigned char hash[EVP_MAX_MD_SIZE];

    unsigned int hashLength = 0;
    int operationResult = EVP_DigestInit_ex(hashContext, EVP_sha1(), NULL);

    if (operationResult == 1) {
        const char* input = data.empty() ? "" : data.data();
        operationResult = EVP_DigestUpdate(hashContext, input, data.size());
    }
    if (operationResult == 1)
        operationResult = EVP_DigestFinal_ex(hashContext, hash, &hashLength);

    EVP_MD_CTX_free(hashContext);

    if (operationResult != 1 || hashLength != 20)
        throw VcsException("SHA-1 calculation failed");

    string digits = "0123456789abcdef";
    string result = "";

    for (unsigned int i = 0; i < hashLength; i++) {
        result += digits[hash[i] >> 4];
        result += digits[hash[i] & 0x0F];
    }

    return result;
}

string Hasher::hashBlob(string content) {
    string objectData = addHeader("blob", content);
    return calculateSHA1(objectData);
}

bool Hasher::isContentChanged(string content, string previousHash) {
    return hashBlob(content) != previousHash;
}

string Hasher::hashCommit(string parentHash, MyArrayList<TrackedFile>& files,string author, long long timestamp, string message) {

    MyArrayList<string> paths;
    MyArrayList<string> hashes;

    int i = 0;
    while (i < files.size()) {
        paths.add(files.get(i).getRelativePath());
        hashes.add(files.get(i).getFileHash());
        i++;
    }
    for (int i = 0; i < paths.size() - 1; i++) {
        for (int j = 0; j < paths.size() - i - 1; j++) {
            if (paths.get(j) > paths.get(j + 1)) {
                string tempPath = paths.get(j);
                paths.set(j, paths.get(j + 1));
                paths.set(j + 1, tempPath);

                string tempHash = hashes.get(j);
                hashes.set(j, hashes.get(j + 1));
                hashes.set(j + 1, tempHash);
            }
        }
    }
    string commitContent = "";

    commitContent += "parent " + parentHash + "\n";

    i = 0;
    while (i < paths.size()) {
        commitContent += "file " + paths.get(i) + " " + hashes.get(i) + "\n";
        i++;
    }
    commitContent += "author " + author + "\n";
    commitContent += "timestamp " + to_string(timestamp) + "\n";
    commitContent += "\n";
    commitContent += message;

    string objectData = addHeader("commit", commitContent);

    return calculateSHA1(objectData);
}

void Hasher::hashChunks(const string& content, MyArrayList<Chunk>& chunks) {
    for (int i = 0; i < chunks.size(); i++) {
        Chunk& chunk = chunks.get(i);
        chunk.setHash(calculateSHA1(content.substr(chunk.getStart(), chunk.getSize())));
    }
}


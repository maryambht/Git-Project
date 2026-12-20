#ifndef TRACKED_FILE_H
#define TRACKED_FILE_H

#include <string>
using namespace std;

enum StorageType {
    PHYSICAL,
    POINTER
};

class TrackedFile {
private:
    string relativePath;
    string fileHash;
    string physicalCommitId;

public:
    TrackedFile();
    TrackedFile(string filePath, string fileHash);
    TrackedFile(string filePath, string fileHash, string physicalCommitId);

    const string& getRelativePath() const;
    const string& getFileHash() const;
    const string& getSourceCommitId() const;
    StorageType getStorageType() const;
};

#endif
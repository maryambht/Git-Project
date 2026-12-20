
#ifndef STAGEDFILE_H
#define STAGEDFILE_H

#include <string>
#include "ChangeType.h"

using namespace std;

class StagedFile {
private:
    string relativePath;
    ChangeType changeType;
    string fileHash;

public:
    StagedFile();
    StagedFile(const string& relativePath, ChangeType changeType, const string& fileHash);

    const string& getRelativePath() const;
    ChangeType getChangeType() const;
    const string& getFileHash() const;

    bool isAdded() const;
    bool isModified() const;
    bool isDeleted() const;
    void getAll(MyArrayList<string>& keys, MyArrayList<StagedFile>& values);
};

#endif


#include "TrackedFile.h"

TrackedFile::TrackedFile() {}

TrackedFile::TrackedFile(string filePath, string fileHash): relativePath(filePath), fileHash(fileHash) {
}

TrackedFile::TrackedFile(string filePath, string fileHash, string physicalCommitId): relativePath(filePath), fileHash(fileHash), physicalCommitId(physicalCommitId) {
}

const string& TrackedFile::getRelativePath() const {
    return relativePath;
}

const string& TrackedFile::getFileHash() const {
    return fileHash;
}

const string& TrackedFile::getSourceCommitId() const {
    return physicalCommitId;
}

StorageType TrackedFile::getStorageType() const {
    if (physicalCommitId.empty()) {
        return PHYSICAL;
    }
    else {
        return POINTER;
    }
}
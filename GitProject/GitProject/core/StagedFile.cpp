
#include "StagedFile.h"

StagedFile::StagedFile() : changeType(ChangeType::ADDED) {
}
StagedFile::StagedFile(const string& relativePath, ChangeType changeType, const string& contentHash)
    : relativePath(relativePath), changeType(changeType), fileHash(contentHash) {
}

const string& StagedFile::getRelativePath() const {
    return relativePath;
}

ChangeType StagedFile::getChangeType() const {
    return changeType;
}

const string& StagedFile::getFileHash() const {
    return fileHash;
}

bool StagedFile::isAdded() const {
    return changeType.getType() == ChangeType::ADDED;
}

bool StagedFile::isModified() const {
    return changeType.getType() == ChangeType::MODIFIED;
}

bool StagedFile::isDeleted() const {
    return changeType.getType() == ChangeType::DELETED;
}
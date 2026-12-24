#include "FileChange.h"

FileChange::FileChange() : path(""), changeType(ChangeType::MODIFIED) {
}

FileChange::FileChange(const string& path, ChangeType changeType)
    : path(path), changeType(changeType) {
}

const string& FileChange::getPath() const {
    return path;
}

ChangeType FileChange::getChangeType() const {
    return changeType;
}

MyArrayList<LineChange>& FileChange::getLines() {
    return lines;
}

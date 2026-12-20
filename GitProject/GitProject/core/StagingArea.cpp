#include "StagingArea.h"

void StagingArea::add(const StagedFile& file) {
    stagedFileEntries.insert(file.getRelativePath(), file);
}

bool StagingArea::remove(const string& relativePath) {
    return stagedFileEntries.remove(relativePath);
}

StagedFile* StagingArea::search(const string& relativePath) {
    return stagedFileEntries.search(relativePath);
}

void StagingArea::clear() {
    stagedFileEntries.clear();
}

int StagingArea::size() {
    return stagedFileEntries.size();
}

bool StagingArea::isEmpty() {
    return stagedFileEntries.isEmpty();
}
void StagingArea::getAll(MyArrayList<string>& keys, MyArrayList<StagedFile>& values) {
    stagedFileEntries.inorder(keys, values);
}

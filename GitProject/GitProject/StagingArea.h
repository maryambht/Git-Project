
#ifndef STAGINGAREA_H
#define STAGINGAREA_H

#include <string>
#include "AVLTree.h"
#include "StagedFile.h"

using namespace std;

class StagingArea {
private:
    AVLTree<string, StagedFile> stagedFileEntries;

public:
    void add(const StagedFile& file);
    bool remove(const string& relativePath);
    StagedFile* search(const string& relativePath);

    void clear();
    int size();
    bool isEmpty();
};

#endif
#pragma once

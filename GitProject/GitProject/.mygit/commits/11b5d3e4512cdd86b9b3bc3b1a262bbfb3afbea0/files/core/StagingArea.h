#ifndef STAGINGAREA_H
#define STAGINGAREA_H

#include <string>
#include "../dataStructers/AVLTree.h"
#include "StagedFile.h"
#include "../dataStructers/MyArrayList.h"

using namespace std;

class StagingArea {
private:

    AVLTree<StagedFile> stagedFileEntries;

public:
    void add(const StagedFile& file);
    bool remove(const string& relativePath);
    StagedFile* search(const string& relativePath);
    void getAll(MyArrayList<string>& keys, MyArrayList<StagedFile>& values);
    void clear();
    int size();
    bool isEmpty();
};

#endif


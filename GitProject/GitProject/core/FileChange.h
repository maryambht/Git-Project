#ifndef FILECHANGE_H
#define FILECHANGE_H

#include <string>
#include "ChangeType.h"
#include "LineChange.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

class FileChange {
private:
    string path;
    ChangeType changeType;
    MyArrayList<LineChange> lines;

public:
    FileChange();
    FileChange(const string& path, ChangeType changeType);

    const string& getPath() const;
    ChangeType getChangeType() const;
    MyArrayList<LineChange>& getLines();
};

#endif

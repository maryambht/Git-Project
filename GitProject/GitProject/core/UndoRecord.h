#ifndef UNDO_RECORD_H
#define UNDO_RECORD_H
#include <string>
using namespace std;
struct UndoRecord {
    string branch;
    string commitId;
    UndoRecord() {}
    UndoRecord(const string& b, const string& c) :branch(b), commitId(c) {}
};
#endif

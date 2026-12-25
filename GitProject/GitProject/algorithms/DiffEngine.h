
#ifndef DIFF_ENGINE_H
#define DIFF_ENGINE_H

#include <string>
#include "ILineMatcher.h"
#include "../core/LineChange.h"
#include "../dataStructers/MyArrayList.h"

using namespace std;

class DiffEngine {
private:
    ILineMatcher& matcher;

    static void splitLines(
        const string& content,
        MyArrayList<string>& lines,
        bool keepNewline = false
    );

public:
    explicit DiffEngine(ILineMatcher& matcher);
    virtual ~DiffEngine() {}

    static string createConflict(
        string oursContent,
        string theirsContent
    );

    static bool existsConflict(string content);

    virtual void diffLines(
        const string& oldContent,
        const string& newContent,
        MyArrayList<LineChange>& result
    );

    virtual string mergeLines(
        const string& baseContent,
        const string& oursContent,
        const string& theirsContent,
        bool& hasConflict
    );

    virtual string mergeWithoutBase(
        const string& oursContent,
        const string& theirsContent,
        bool& hasConflict
    );
};

#endif

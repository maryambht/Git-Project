#ifndef DIFF_ENGINE_H
#define DIFF_ENGINE_H

#include <string>
using namespace std;

class DiffEngine {
private:

    static void findMatch(MyArrayList<string>& a, MyArrayList<string>& b,
        MyArrayList<int>& matchOfA);

    static void splitLines(const string& content, MyArrayList<string>& lines);

public:
    static string createConflict(string oursContent, string theirsContent);
    static bool existsConflict(string content);

    static string mergeLines(const string& baseContent, const string& oursContent,
        const string& theirsContent, bool& hasConflict);

};

#endif
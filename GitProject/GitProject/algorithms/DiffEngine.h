#ifndef DIFF_ENGINE_H
#define DIFF_ENGINE_H

#include <string>
using namespace std;

class DiffEngine {
public:
    static string createConflict(string oursContent, string theirsContent);
    static bool existsConflict(string content);
};

#endif
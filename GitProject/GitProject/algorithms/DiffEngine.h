#ifndef DIFF_ENGINE_H
#define DIFF_ENGINE_H

#include <string>
using namespace std;

class DiffEngine {
public:
    string createConflict(string oursContent, string theirsContent);
    bool existsConflict(string content);
};

#endif
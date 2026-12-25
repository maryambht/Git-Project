
#ifndef LINEMATCHER_H
#define LINEMATCHER_H

#include <string>
#include "ILineMatcher.h"
using namespace std;

class LineMatcher : public ILineMatcher {
public:
    void findMatch(
        MyArrayList<string>& a,
        MyArrayList<string>& b,
        MyArrayList<int>& matchOfA
    ) override;
};

#endif

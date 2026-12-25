#ifndef ILINE_MATCHER_H
#define ILINE_MATCHER_H

#include <string>
#include "../dataStructers/MyArrayList.h"
using namespace std;

class ILineMatcher {
public:
    virtual ~ILineMatcher() {}

    virtual void findMatch(MyArrayList<string>& a, MyArrayList<string>& b,
        MyArrayList<int>& matchOfA) = 0;
};

#endif

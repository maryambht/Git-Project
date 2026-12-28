#ifndef IREPOSITORY_CHANGE_LISTENER_H
#define IREPOSITORY_CHANGE_LISTENER_H

#include <string>
#include "Commit.h"
using namespace std;

class IChangeListener {
public:
    virtual ~IChangeListener() {}

    virtual void onNewCommit(const Commit& commit) = 0;
    virtual void onNewBranch(const string& branchName) = 0;
};

#endif

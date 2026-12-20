#ifndef CONFLICT_H
#define CONFLICT_H

#include <string>
using namespace std;

class Conflict {
private:
    string filePath;
    string oursHash;
    string theirsHash;

public:
    Conflict();
    Conflict(const string& filePath, const string& oursHash, const string& theirsHash);

    const string& getFilePath() const;


    const string& getOursHash() const;


    const string& getTheirsHash() const;

    bool isOursExists() const;

    bool isTheirsExists() const;
};

#endif
#pragma once

#ifndef ISEARCH_SERVICE_H
#define ISEARCH_SERVICE_H

#include <string>
#include "../core/Commit.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

// One contract for both search methods:
//  - simpleSearch: plain keyword search by full BST traversal (no prefix)
//  - prefixSearch: fast prefix search with MyTrie (branches + commits)
class ISearchService {
public:
    virtual ~ISearchService() {}

    // keyword = substring of the commit message (case-insensitive)
    virtual void simpleSearch(const string& keyword,
        MyArrayList<Commit*>& result) = 0;

    // prefix = start of a word in the message / of a branch name
    // branches sorted by name; commits newest to oldest, no duplicates
    virtual void prefixSearch(const string& prefix,
        MyArrayList<string>& branches,
        MyArrayList<Commit*>& commits) = 0;
};

#endif

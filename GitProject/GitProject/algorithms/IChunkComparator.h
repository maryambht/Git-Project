#ifndef ICHUNK_COMPARATOR_H
#define ICHUNK_COMPARATOR_H

#include "../core/Chunk.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

class IChunkComparator {
public:
    virtual ~IChunkComparator() {}
    virtual int compare(MyArrayList<Chunk>& previous,
        MyArrayList<Chunk>& current, MyArrayList<Chunk>& result) = 0;
};

#endif

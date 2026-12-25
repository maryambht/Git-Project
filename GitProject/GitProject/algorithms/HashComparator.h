#ifndef HASH_COMPARATOR_H
#define HASH_COMPARATOR_H

#include "IChunkComparator.h"
using namespace std;

class HashComparator : public IChunkComparator {
public:
    int compare(MyArrayList<Chunk>& previous, MyArrayList<Chunk>& current,
        MyArrayList<Chunk>& result) override;
};

#endif

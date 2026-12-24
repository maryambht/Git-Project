#ifndef HASH_COMPARATOR_H
#define HASH_COMPARATOR_H

#include "../core/Chunk.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;


class HashComparator {
public:

    static void compare(MyArrayList<Chunk>& previous,MyArrayList<Chunk>& current, MyArrayList<Chunk>& result);

    static void markAllNew(MyArrayList<Chunk>& current, MyArrayList<Chunk>& result);
};

#endif

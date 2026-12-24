#include "HashComparator.h"
#include "../dataStructers/MyHashMap.h"

void HashComparator::compare(MyArrayList<Chunk>& previous,
    MyArrayList<Chunk>& current,
    MyArrayList<Chunk>& result) {

    MyHashMap<int> available;

    for (int i = 0; i < previous.size(); i++) {
        string hash = previous.get(i).getHash();
        int* count = available.search(hash);

        if (count == NULL)
            available.insert(hash, 1);
        else
            (*count)++;
    }

    result.clear();

    for (int i = 0; i < current.size(); i++) {
        Chunk chunk = current.get(i);
        int* count = available.search(chunk.getHash());

        if (count != NULL && *count > 0) {
            (*count)--;
            chunk.setChanged(false);
        }
        else {
            chunk.setChanged(true);
        }
        result.add(chunk);
    }
}

void HashComparator::markAllNew(MyArrayList<Chunk>& current, MyArrayList<Chunk>& result) {
    result.clear();

    for (int i = 0; i < current.size(); i++) {
        Chunk chunk = current.get(i);
        chunk.setChanged(true);
        result.add(chunk);
    }
}

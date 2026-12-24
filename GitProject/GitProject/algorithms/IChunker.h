#ifndef ICHUNKER_H
#define ICHUNKER_H

#include <string>
#include "../core/Chunk.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;

class IChunker {
public:
    virtual ~IChunker() {}
    virtual void split(const string& data, MyArrayList<Chunk>& chunks) = 0;
};

#endif
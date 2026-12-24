#ifndef CHUNK_H
#define CHUNK_H

#include <string>
#include <cstddef>
using namespace std;

class Chunk {
private:
    size_t start;
    size_t end;
    string hash;
    bool changed;

public:
    Chunk();
    Chunk(size_t start, size_t end);

    size_t getStart() const;
    size_t getEnd() const;
    size_t getSize() const;
    const string& getHash() const;
    bool isChanged() const;

    void setHash(const string& hash);
    void setChanged(bool changed);
};

#endif

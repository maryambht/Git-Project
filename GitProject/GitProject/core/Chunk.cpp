#include "Chunk.h"

Chunk::Chunk() : start(0), end(0), hash(""), changed(false) {
}

Chunk::Chunk(size_t start, size_t end) : start(start), end(end), hash(""), changed(false) {
}

size_t Chunk::getStart() const {
    return start;
}

size_t Chunk::getEnd() const {
    return end;
}

size_t Chunk::getSize() const {
    return end - start;
}

const string& Chunk::getHash() const {
    return hash;
}

bool Chunk::isChanged() const {
    return changed;
}

void Chunk::setHash(const string& newHash) {
    hash = newHash;
}

void Chunk::setChanged(bool newChanged) {
    changed = newChanged;
}

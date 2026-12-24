#include "FastCDC.h"
#include "../exception/VcsException.h"


static const unsigned long long* gearTable() {
    static unsigned long long table[256];
    static bool ready = false;

    if (!ready) {
        unsigned long long state = 0x9E3779B97F4A7C15ULL;

        for (int i = 0; i < 256; i++) {
            state += 0x9E3779B97F4A7C15ULL;
            unsigned long long z = state;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
            table[i] = z ^ (z >> 31);
        }
        ready = true;
    }
    return table;
}


static unsigned long long makeMask(int bits) {
    return ((1ULL << bits) - 1ULL) << (64 - bits);
}

FastCDC::FastCDC(size_t minSize, size_t avgSize, size_t maxSize)
    : minSize(minSize), avgSize(avgSize), maxSize(maxSize) {

    if (!(minSize < avgSize && avgSize < maxSize))
        throw VcsException("invalid FastCDC sizes: require min < avg < max");

    if ((avgSize & (avgSize - 1)) != 0)
        throw VcsException("FastCDC average size must be a power of two");

    int bits = 0;
    while (((size_t)1 << bits) < avgSize)
        bits++;

    if (bits < 4)
        throw VcsException("FastCDC average size is too small");


    maskSmall = makeMask(bits + 2);
    maskLarge = makeMask(bits - 2);
}

size_t FastCDC::findCutPoint(const unsigned char* data, size_t length) {
    if (length <= minSize)
        return length;

    if (length > maxSize)
        length = maxSize;

    size_t normal = avgSize;
    if (length < normal)
        normal = length;

    const unsigned long long* gear = gearTable();
    unsigned long long fingerprint = 0;
    size_t i = minSize;   

    for (; i < normal; i++) {
        fingerprint = (fingerprint << 1) + gear[data[i]];
        if ((fingerprint & maskSmall) == 0)
            return i + 1;
    }

    for (; i < length; i++) {
        fingerprint = (fingerprint << 1) + gear[data[i]];
        if ((fingerprint & maskLarge) == 0)
            return i + 1;
    }

    return length;
}

void FastCDC::split(const string& data, MyArrayList<Chunk>& chunks) {
    chunks.clear();

    const unsigned char* bytes = (const unsigned char*)data.data();
    size_t position = 0;

    while (position < data.size()) {
        size_t length = findCutPoint(bytes + position, data.size() - position);
        chunks.add(Chunk(position, position + length));
        position += length;
    }
}

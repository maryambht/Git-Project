#ifndef FASTCDC_H
#define FASTCDC_H

#include <string>
#include <cstddef>
#include "IChunker.h"
using namespace std;

class FastCDC : public IChunker {
private:
    size_t minSize;
    size_t avgSize;
    size_t maxSize;
    unsigned long long maskSmall;
    unsigned long long maskLarge;

    size_t findCutPoint(const unsigned char* data, size_t length);

public:
    FastCDC(size_t minSize = 64, size_t avgSize = 256, size_t maxSize = 1024);

    void split(const string& data, MyArrayList<Chunk>& chunks) override;
};

#endif
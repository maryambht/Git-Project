#ifndef FASTCDC_H
#define FASTCDC_H

#include <string>
#include "../core/Chunk.h"
#include "../dataStructers/MyArrayList.h"
using namespace std;


class FastCDC {
private:
    size_t minSize;
    size_t avgSize;
    size_t maxSize;
    unsigned long long maskSmall;
    unsigned long long maskLarge;

    size_t findCutPoint(const unsigned char* data, size_t length);

public:

    FastCDC(size_t minSize = 2048, size_t avgSize = 8192, size_t maxSize = 65536);

    void split(const string& data, MyArrayList<Chunk>& chunks);
};

#endif

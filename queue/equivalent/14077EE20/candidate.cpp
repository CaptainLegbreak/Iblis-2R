// Copies a span of 4-byte values into a small array that keeps up to 3 in place and moves to the heap (top bit of
// the count) when it grows: clears it, grows it through 0x14077EED0 when the span is larger than its capacity, then
// copies the values in.
#include <string.h>

struct Span_000000014077EE20
{
    const unsigned int* pData;   // 0x00
    unsigned int nCount;         // 0x08
};

struct Array_000000014077EE20
{
    unsigned int nCount;         // 0x00  top bit: pHeap holds the values
    unsigned int nPad04;
    union
    {
        struct
        {
            unsigned int* pHeap;     // 0x08
            unsigned int nCapacity;  // 0x10
        };
        unsigned char aInline[0xF];  // 0x08
    };

    bool OnHeap() const
    {
        return (nCount & 0x80000000) != 0;
    }

    unsigned int* Data()
    {
        if (nCount & 0x80000000)
            return pHeap;
        return reinterpret_cast<unsigned int*>((reinterpret_cast<unsigned long long>(aInline) + 3) & ~3ull);
    }

    unsigned int Capacity() const
    {
        if (!OnHeap())
            return 3;
        return nCapacity;
    }

    void SetCount(unsigned int nNew)
    {
        nCount = (nCount & 0x80000000) | nNew;
    }

    bool sub_000000014077EED0(unsigned int nCapacityNeeded);   // 0x000000014077EED0

    void sub_000000014077EE20(const Span_000000014077EE20& tSource);
};

// 0x000000014077EE20
void Array_000000014077EE20::sub_000000014077EE20(const Span_000000014077EE20& tSource)
{
    unsigned int* pData = Data();
    if (tSource.pData == pData)
        return;
    SetCount(0);
    if (!tSource.pData)
        return;
    unsigned int nNew = tSource.nCount;
    if (!nNew)
        return;
    if (nNew > Capacity())
    {
        if (!sub_000000014077EED0(nNew))
            return;
        SetCount(nNew);
    }
    SetCount(nNew);
    memcpy(Data(), tSource.pData, nNew * sizeof(unsigned int));
}

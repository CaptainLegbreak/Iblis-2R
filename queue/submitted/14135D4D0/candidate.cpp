#include <cstring>

void* sub_00000001407C3B00(unsigned long long);   // 0x00000001407C3B00
void sub_00000001407C3A90(void*, unsigned long long);   // 0x00000001407C3A90
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs the verified body throws the vector-too-long length error and never returns; the original ends this arm with int3

// The engine's byte vector (first, last, end).
struct ByteVector_14135D4D0
{
    unsigned char* pFirst;                  // 0x00
    unsigned char* pLast;                   // 0x08
    unsigned char* pEnd;                    // 0x10

    static unsigned long long MaxSize() { return 0x7FFFFFFFFFFFFFFFull; }

    unsigned long long CalculateGrowth(unsigned long long nNewSize) const
    {
        const unsigned long long nOldCapacity = pEnd - pFirst;
        const unsigned long long nMax = MaxSize();
        if (nOldCapacity > nMax - nOldCapacity / 2)
            return nMax;
        const unsigned long long nGeometric = nOldCapacity + nOldCapacity / 2;
        if (nGeometric < nNewSize)
            return nNewSize;
        return nGeometric;
    }

    void ResizeReallocate(unsigned long long nNewSize)
    {
        if (nNewSize > MaxSize())
            sub_00000001401B4B70();
        const unsigned long long nOldSize = pLast - pFirst;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        unsigned char* pNew = static_cast<unsigned char*>(sub_00000001407C3B00(nNewCapacity));
        memset(pNew + nOldSize, 0, nNewSize - nOldSize);
        memcpy(pNew, pFirst, pLast - pFirst);
        if (pFirst)
            sub_00000001407C3A90(pFirst, pEnd - pFirst);
        pFirst = pNew;
        pLast = pNew + nNewSize;
        pEnd = pNew + nNewCapacity;
    }

    void sub_000000014135D4D0(unsigned long long nNewSize);
};

// Resizes the vector, zero-filling what it adds.
// 0x000000014135D4D0
void ByteVector_14135D4D0::sub_000000014135D4D0(unsigned long long nNewSize)
{
    unsigned char* pOldLast = pLast;
    const unsigned long long nOldSize = pOldLast - pFirst;
    if (nNewSize < nOldSize)
    {
        pLast = pFirst + nNewSize;
        return;
    }
    if (nNewSize > nOldSize)
    {
        const unsigned long long nOldCapacity = pEnd - pFirst;
        if (nNewSize > nOldCapacity)
        {
            ResizeReallocate(nNewSize);
            return;
        }
        const unsigned long long nAdded = nNewSize - nOldSize;
        memset(pOldLast, 0, nAdded);
        pLast = pOldLast + nAdded;
    }
}

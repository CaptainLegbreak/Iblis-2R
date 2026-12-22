struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

struct Span_00000001410CD780
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};

struct Array_00000001410CD780
{
    unsigned int nCount;                    // 0x00  top bit: pHeap holds the values
    union
    {
        unsigned int* pHeap;                // 0x08
        unsigned char aInline[0x20];        // 0x08
    };

    unsigned int Count() const { return nCount & 0x7FFFFFFF; }
    const unsigned int* Data() const
    {
        if ((int)nCount < 0)
            return pHeap;
        return (const unsigned int*)(((unsigned long long)this + 0xB) & ~3ull);
    }
    Span_00000001410CD780 View() const
    {
        Span_00000001410CD780 tView;
        const unsigned int n = Count();
        tView.pData = Data();
        tView.nCount = n;
        return tView;
    }

    void sub_00000001410CD780(const Span_00000001410CD780& tSource);   // 0x00000001410CD780

    Array_00000001410CD780(const Array_00000001410CD780& tOther) : nCount(0) { sub_00000001410CD780(tOther.View()); }
    ~Array_00000001410CD780() { sub_00000001407F08C0((SmallArray_00000001407F08C0*)this); }
    Array_00000001410CD780& operator=(const Array_00000001410CD780& tOther)
    {
        if (&tOther != this)
            sub_00000001410CD780(tOther.View());
        return *this;
    }
};

#include <cstring>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
// iblis: differs callers pass only size, alignment and flags (the retry slot is the callee's own spill)

inline void* Allocate_1410CC110(unsigned long long nSize)
{
    if (!nSize)
        return 0;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 16, 0);
    return sub_00000001407E2F70(nSize, 16, 0);
}

// A block of data (16-byte aligned, low pointer bits are tags) with its index set and layout: n38 bytes, or n38 per
// element for n30 elements when bit 0 of the flags is set.
struct Block_1410CC110
{
    void* pData;                            // 0x00
    Array_00000001410CD780 tValues;         // 0x08
    unsigned int nCount;                    // 0x30
    unsigned int nUsed;                     // 0x34
    unsigned int nStride;                   // 0x38
    unsigned int nFlags;                    // 0x3C

    unsigned int Size() const { return (nFlags & 1) ? nStride * nCount : nStride; }
    Block_1410CC110(const Block_1410CC110& tOther);
};

// 0x00000001410CC110
Block_1410CC110::Block_1410CC110(const Block_1410CC110& tOther)
    : pData(nullptr), tValues(tOther.tValues)
{
    nCount = tOther.nCount;
    nUsed = tOther.nUsed;
    nStride = tOther.nStride;
    nFlags = tOther.nFlags;
    if (tOther.nUsed && tValues.Count())
    {
        pData = Allocate_1410CC110(tOther.Size());
        if (pData)
            memcpy(pData, (const void*)((unsigned long long)tOther.pData & ~15ull), tOther.Size());
    }
    if (!pData)
    {
        nCount = 0;
        nUsed = 0;
    }
    if (!(nFlags & 1) && !pData)
        nStride = 0;
}

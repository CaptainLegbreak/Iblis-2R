// Copies a span of 4-byte values into a small array that keeps up to 6 in place and moves to the heap (top bit of
// the count) when it grows: clears it, grows it through 0x141014D30 when the span is larger than its capacity, then
// copies the values in.
#include <new>

struct Value_00000001410494B0
{
    unsigned int nValue;

    Value_00000001410494B0(const Value_00000001410494B0& tOther) : nValue(tOther.nValue) {}
};

struct Tag_00000001410494B0 {};
// the engine's placement form: a non-throwing allocation function, so the compiler checks its result
inline void* operator new(size_t, void* p, Tag_00000001410494B0) noexcept { return p; }
inline void operator delete(void*, void*, Tag_00000001410494B0) noexcept {}

struct Span_00000001410494B0
{
    const Value_00000001410494B0* pData;   // 0x00
    unsigned int nCount;         // 0x08
};

struct Array_00000001410494B0
{
    unsigned int nCount;         // 0x00  top bit: pHeap holds the values
    unsigned int nPad04;
    union
    {
        struct
        {
            Value_00000001410494B0* pHeap;   // 0x08
            unsigned int nCapacity;  // 0x10
        };
        unsigned char aInline[0x1B]; // 0x08
    };

    bool OnHeap() const
    {
        return (nCount & 0x80000000) != 0;
    }

    Value_00000001410494B0* Data()
    {
        if (nCount & 0x80000000)
            return pHeap;
        return reinterpret_cast<Value_00000001410494B0*>((reinterpret_cast<unsigned long long>(aInline) + 3) & ~3ull);
    }

    unsigned int Capacity() const
    {
        return OnHeap() ? nCapacity : 6;
    }

    void SetCount(unsigned int nNew)
    {
        nCount = (nCount & 0x80000000) | nNew;
    }

    bool sub_0000000141014D30(unsigned int nCapacityNeeded);   // 0x0000000141014D30

    void sub_00000001410494B0(const Span_00000001410494B0& tSource);
};

// 0x00000001410494B0
void Array_00000001410494B0::sub_00000001410494B0(const Span_00000001410494B0& tSource)
{
    if (tSource.pData == Data())
        return;
    SetCount(0);
    if (!tSource.pData)
        return;
    unsigned int nNew = tSource.nCount;
    if (!nNew)
        return;
    if (nNew > Capacity())
    {
        if (!sub_0000000141014D30(nNew))
            return;
        SetCount(nNew);
    }
    SetCount(nNew);
    Value_00000001410494B0* pDest = Data();
    const Value_00000001410494B0* pSrc = tSource.pData;
    for (unsigned long long i = 0; i < nNew; ++i)
        new (pDest + i, Tag_00000001410494B0()) Value_00000001410494B0(pSrc[i]);
}

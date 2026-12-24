extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550

struct String_1412DD530
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18

    String_1412DD530(const String_1412DD530& tOther);   // 0x0000000140B46FA0
};

void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast);   // 0x00000001412DD530

// The copy guard: destroys what it built unless released.
struct Backout_141440E60
{
    String_1412DD530* pFirst;
    String_1412DD530* pLast;

    explicit Backout_141440E60(String_1412DD530* pDest) : pFirst(pDest), pLast(pDest) {
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (pDest) { _ReadWriteBarrier(); }
}
    ~Backout_141440E60() { sub_00000001412DD530(pFirst, pLast); }

    void EmplaceBack(const String_1412DD530& tValue)
    {
        ::new (static_cast<void*>(pLast)) String_1412DD530(tValue);
        ++pLast;
    }

    String_1412DD530* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

inline String_1412DD530* CopyRange_141440E60(const String_1412DD530* pSource, const String_1412DD530* pSourceEnd, String_1412DD530* pDest)
{
    Backout_141440E60 tBackout(pDest);
    for (; pSource != pSourceEnd; ++pSource)
        tBackout.EmplaceBack(*pSource);
    return tBackout.Release();
}

// A vector of strings (first, last, end of storage).
struct StringVector_141440E60
{
    String_1412DD530* pFirst;
    String_1412DD530* pLast;
    String_1412DD530* pEnd;

    StringVector_141440E60(const StringVector_141440E60& tOther);

    static String_1412DD530* Allocate(unsigned long long nCount)
    {
        if (nCount > 0x7FFFFFFFFFFFFFF)
            sub_0000000140751550();
        return static_cast<String_1412DD530*>(sub_0000000140752F30(nCount * sizeof(String_1412DD530)));
    }

    void Buy(unsigned long long nCount)
    {
        String_1412DD530* pNew = Allocate(nCount);
        pFirst = pNew;
        pLast = pNew;
        pEnd = pNew + nCount;
    }
};

// The vector's copy constructor: allocates exactly the source's size, copies each string, then the copy guard
// destroys its now empty range.
// 0x0000000141440E60
StringVector_141440E60::StringVector_141440E60(const StringVector_141440E60& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
{
    String_1412DD530* pSource = tOther.pFirst;
    String_1412DD530* pSourceEnd = tOther.pLast;
    if (pSource == pSourceEnd)
        return;
    Buy(pSourceEnd - pSource);
    pLast = CopyRange_141440E60(pSource, pSourceEnd, pFirst);
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
[[noreturn]] void sub_00000001407C2090();   // 0x00000001407C2090

struct String_14136BD90
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18

    String_14136BD90(const String_14136BD90& tOther);   // 0x0000000140BC12E0
};

void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast);   // 0x000000014136BD90

// The copy guard: destroys what it built unless released.
struct Backout_1414CF490
{
    String_14136BD90* pFirst;
    String_14136BD90* pLast;

    explicit Backout_1414CF490(String_14136BD90* pDest) : pFirst(pDest), pLast(pDest) {
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (pDest) { _ReadWriteBarrier(); }
}
    ~Backout_1414CF490() { sub_000000014136BD90(pFirst, pLast); }

    void EmplaceBack(const String_14136BD90& tValue)
    {
        ::new (static_cast<void*>(pLast)) String_14136BD90(tValue);
        ++pLast;
    }

    String_14136BD90* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

inline String_14136BD90* CopyRange_1414CF490(const String_14136BD90* pSource, const String_14136BD90* pSourceEnd, String_14136BD90* pDest)
{
    Backout_1414CF490 tBackout(pDest);
    for (; pSource != pSourceEnd; ++pSource)
        tBackout.EmplaceBack(*pSource);
    return tBackout.Release();
}

// A vector of strings (first, last, end of storage).
struct StringVector_1414CF490
{
    String_14136BD90* pFirst;
    String_14136BD90* pLast;
    String_14136BD90* pEnd;

    StringVector_1414CF490(const StringVector_1414CF490& tOther);

    static String_14136BD90* Allocate(unsigned long long nCount)
    {
        if (nCount > 0x7FFFFFFFFFFFFFF)
            sub_00000001407C2090();
        return static_cast<String_14136BD90*>(sub_00000001407C3B00(nCount * sizeof(String_14136BD90)));
    }

    void Buy(unsigned long long nCount)
    {
        String_14136BD90* pNew = Allocate(nCount);
        pFirst = pNew;
        pLast = pNew;
        pEnd = pNew + nCount;
    }
};

// The vector's copy constructor: allocates exactly the source's size, copies each string, then the copy guard
// destroys its now empty range.
// 0x00000001414CF490
StringVector_1414CF490::StringVector_1414CF490(const StringVector_1414CF490& tOther) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
{
    String_14136BD90* pSource = tOther.pFirst;
    String_14136BD90* pSourceEnd = tOther.pLast;
    if (pSource == pSourceEnd)
        return;
    Buy(pSourceEnd - pSource);
    pLast = CopyRange_1414CF490(pSource, pSourceEnd, pFirst);
}

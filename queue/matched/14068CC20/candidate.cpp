extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14068CC20
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    long nWeaks;                            // 0x0C
};

inline bool IncrementIfNonZero_14068CC20(RefCount_14068CC20* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A reference made strong on copy; null when the object is already gone.
struct Handle_14068CC20
{
    void* pObject;                          // 0x00
    RefCount_14068CC20* pRep;               // 0x08

    Handle_14068CC20(const Handle_14068CC20& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_14068CC20(pRep))
            pObject = nullptr;
    }
};

struct StringView_1404DA380;
struct String_1404DA380;
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380

// String with a 48-byte inline buffer.
struct String_14068CC20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x30];                     // 0x18

    String_14068CC20(const String_14068CC20& tOther)
    {
        sub_00000001404DA380((String_1404DA380*)this, (const StringView_1404DA380*)&tOther);
    }
};

struct Pair_14068CC20
{
    float x;                                // 0x00
    float y;                                // 0x04
};

struct Object_14068CC20
{
    Handle_14068CC20 tOwner;                // 0x00
    int n10;                                // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    String_14068CC20 t28;                   // 0x28
    String_14068CC20 t70;                   // 0x70
    String_14068CC20 tB8;                   // 0xB8
    Pair_14068CC20 f100;                    // 0x100
    bool b108;                              // 0x108

    Object_14068CC20(const Object_14068CC20& tOther);
};

// Copy constructor.
// 0x000000014068CC20
Object_14068CC20::Object_14068CC20(const Object_14068CC20& tOther)
    : tOwner(tOther.tOwner), n10(tOther.n10), p18(tOther.p18), n20(tOther.n20), t28(tOther.t28), t70(tOther.t70),
      tB8(tOther.tB8), f100(tOther.f100), b108(tOther.b108)
{
}

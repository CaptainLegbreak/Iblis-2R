extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1406FC850
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    long nWeaks;                            // 0x0C
};

inline bool IncrementIfNonZero_1406FC850(RefCount_1406FC850* pRep)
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
struct Handle_1406FC850
{
    void* pObject;                          // 0x00
    RefCount_1406FC850* pRep;               // 0x08

    Handle_1406FC850(const Handle_1406FC850& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1406FC850(pRep))
            pObject = nullptr;
    }
};

struct StringView_140548BD0;
struct String_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pString, const StringView_140548BD0* pSource);   // 0x0000000140548BD0

// String with a 48-byte inline buffer.
struct String_1406FC850
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x30];                     // 0x18

    String_1406FC850(const String_1406FC850& tOther)
    {
        sub_0000000140548BD0((String_140548BD0*)this, (const StringView_140548BD0*)&tOther);
    }
};

struct Pair_1406FC850
{
    float x;                                // 0x00
    float y;                                // 0x04
};

struct Object_1406FC850
{
    Handle_1406FC850 tOwner;                // 0x00
    int n10;                                // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    String_1406FC850 t28;                   // 0x28
    String_1406FC850 t70;                   // 0x70
    String_1406FC850 tB8;                   // 0xB8
    Pair_1406FC850 f100;                    // 0x100
    bool b108;                              // 0x108

    Object_1406FC850(const Object_1406FC850& tOther);
};

// Copy constructor.
// 0x00000001406FC850
Object_1406FC850::Object_1406FC850(const Object_1406FC850& tOther)
    : tOwner(tOther.tOwner), n10(tOther.n10), p18(tOther.p18), n20(tOther.n20), t28(tOther.t28), t70(tOther.t70),
      tB8(tOther.tB8), f100(tOther.f100), b108(tOther.b108)
{
}

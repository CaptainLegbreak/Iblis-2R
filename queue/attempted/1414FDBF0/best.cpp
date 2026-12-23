extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_000000014181F3D0[];   // 0x000000014181F3D0
extern const char g_000000014181F408[];   // 0x000000014181F408

struct String_1414FDBF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    String_1414FDBF0(const String_1414FDBF0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_1414FDBF0()
    {
        if (nCapacity >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct RefCount_1414FDBF0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
template<class T> struct Shared_1414FDBF0
{
    T* pObject;                             // 0x00
    RefCount_1414FDBF0* pCount;             // 0x08

    Shared_1414FDBF0(const Shared_1414FDBF0& t) : pObject(t.pObject), pCount(t.pCount)
    {
        if (pCount && !pCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Limits_1414FDBF0
{
    char unk0x00[0x30];
    unsigned int nHas0 : 1;                 // 0x30
    unsigned int nHasFirst : 1;
    unsigned int nHasSecond : 1;
    char unk0x34[0xC];
    unsigned long long nFirst;              // 0x40
    unsigned long long nSecond;             // 0x48
};
struct Optional_1414FDBF0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_1414FDBF0() : bHasValue(false) {}
    Optional_1414FDBF0& operator=(unsigned long long n)
    {
        nValue = n;
        if (!bHasValue)
            bHasValue = true;
        return *this;
    }
};
struct Object_1414FDBF0
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl2;                     // 0x08
    Shared_1414FDBF0<void> tOwner;          // 0x10
    Shared_1414FDBF0<Limits_1414FDBF0> tLimits;   // 0x20
    String_1414FDBF0 tFirst;                // 0x30
    String_1414FDBF0 tSecond;               // 0x58
    String_1414FDBF0 tThird;                // 0x80
    int nKind;                              // 0xA8
    unsigned long long nB0;                 // 0xB0
    Optional_1414FDBF0 tMinimum;            // 0xB8
    Optional_1414FDBF0 tMaximum;            // 0xC8
    void* pD8;                              // 0xD8
    void* pE0;                              // 0xE0
    int nE8;                                // 0xE8
    void* pF0;                              // 0xF0
    void* pF8;                              // 0xF8

    Object_1414FDBF0(const Shared_1414FDBF0<void>& tOwner_, String_1414FDBF0 tFirst_, String_1414FDBF0 tSecond_, String_1414FDBF0 tThird_, int nKind_, const Shared_1414FDBF0<Limits_1414FDBF0>& tLimits_, const unsigned long long& n);
};

// 0x00000001414FDBF0
Object_1414FDBF0::Object_1414FDBF0(const Shared_1414FDBF0<void>& tOwner_, String_1414FDBF0 tFirst_, String_1414FDBF0 tSecond_, String_1414FDBF0 tThird_, int nKind_, const Shared_1414FDBF0<Limits_1414FDBF0>& tLimits_, const unsigned long long& n)
    : pVtbl(g_000000014181F3D0), pVtbl2(g_000000014181F408), tOwner(tOwner_), tLimits(tLimits_), tFirst(tFirst_), tSecond(tSecond_), tThird(tThird_), nKind(nKind_), nB0(n), pD8(nullptr), pE0(nullptr), nE8(0), pF0(nullptr), pF8(nullptr)
{
    if (tLimits.pObject)
    {
        if (tLimits.pObject->nHasFirst)
            tMinimum = tLimits.pObject->nFirst;
        if (tLimits.pObject->nHasSecond)
            tMaximum = tLimits.pObject->nSecond;
    }
}

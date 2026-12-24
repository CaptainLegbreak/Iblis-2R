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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141732748[];   // 0x0000000141732748
extern const char g_0000000141732730[];   // 0x0000000141732730

struct String_14146F5C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    String_14146F5C0(const String_14146F5C0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_14146F5C0()
    {
        if (nCapacity >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct RefCount_14146F5C0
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
template<class T> struct Shared_14146F5C0
{
    T* pObject;                             // 0x00
    RefCount_14146F5C0* pCount;             // 0x08

    Shared_14146F5C0(const Shared_14146F5C0& t) : pObject(t.pObject), pCount(t.pCount)
    {
        if (pCount && !pCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Limits_14146F5C0
{
    char unk0x00[0x30];
    unsigned int nHas0 : 1;                 // 0x30
    unsigned int nHasFirst : 1;
    unsigned int nHasSecond : 1;
    char unk0x34[0xC];
    unsigned long long nFirst;              // 0x40
    unsigned long long nSecond;             // 0x48
};
struct Optional_14146F5C0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_14146F5C0() : bHasValue(false) {}
    Optional_14146F5C0& operator=(unsigned long long n)
    {
        nValue = n;
        if (!bHasValue)
            bHasValue = true;
        return *this;
    }
};
struct Object_14146F5C0
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl2;                     // 0x08
    Shared_14146F5C0<void> tOwner;          // 0x10
    Shared_14146F5C0<Limits_14146F5C0> tLimits;   // 0x20
    String_14146F5C0 tFirst;                // 0x30
    String_14146F5C0 tSecond;               // 0x58
    String_14146F5C0 tThird;                // 0x80
    int nKind;                              // 0xA8
    unsigned long long nB0;                 // 0xB0
    Optional_14146F5C0 tMinimum;            // 0xB8
    Optional_14146F5C0 tMaximum;            // 0xC8
    void* pD8;                              // 0xD8
    void* pE0;                              // 0xE0
    int nE8;                                // 0xE8
    void* pF0;                              // 0xF0
    void* pF8;                              // 0xF8

    Object_14146F5C0(const Shared_14146F5C0<void>& tOwner_, String_14146F5C0 tFirst_, String_14146F5C0 tSecond_, String_14146F5C0 tThird_, int nKind_, const Shared_14146F5C0<Limits_14146F5C0>& tLimits_, const unsigned long long& n);
};

// 0x000000014146F5C0
Object_14146F5C0::Object_14146F5C0(const Shared_14146F5C0<void>& tOwner_, String_14146F5C0 tFirst_, String_14146F5C0 tSecond_, String_14146F5C0 tThird_, int nKind_, const Shared_14146F5C0<Limits_14146F5C0>& tLimits_, const unsigned long long& n)
    : pVtbl(g_0000000141732748), pVtbl2(g_0000000141732730), tOwner(tOwner_), tLimits(tLimits_), tFirst(tFirst_), tSecond(tSecond_), tThird(tThird_), nKind(nKind_), nB0(n), pD8(nullptr), pE0(nullptr), nE8(0), pF0(nullptr), pF8(nullptr)
{
    if (tLimits.pObject)
    {
        if (tLimits.pObject->nHasFirst)
            tMinimum = tLimits.pObject->nFirst;
        if (tLimits.pObject->nHasSecond)
            tMaximum = tLimits.pObject->nSecond;
    }
}

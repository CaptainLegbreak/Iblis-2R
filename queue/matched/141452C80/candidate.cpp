// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_141454520
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct String_141454520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[0x10];                     // 0x18

    ~String_141454520()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Shared_141454520
{
    void* pObject;                          // 0x00
    RefCount_141454520* pRep;               // 0x08

    __forceinline Shared_141454520() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared_141454520(Shared_141454520&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline Shared_141454520& operator=(Shared_141454520&& t)
    {
        void* const p = pObject;
        RefCount_141454520* const r = pRep;
        pObject = t.pObject;
        pRep = t.pRep;
        t.pObject = p;
        t.pRep = r;
        return *this;
    }
    ~Shared_141454520()
    {
        RefCount_141454520* pRepCopy = pRep;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

template <class T> struct Optional_141454520
{
    union { T tValue; };
    bool bHasValue;

    ~Optional_141454520()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// The same string, whose top capacity bit is a field of its own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // the top bit: the characters are in the local buffer
    char aBuffer[16];                       // 0x18

    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Owner_14146CD00
{
    String_1400357E0 sub_000000014146CD00();   // 0x000000014146CD00
    // iblis: differs it returns the text in the memory of the caller, which the definition names as its second argument
};

struct Name_141455460;
struct sub_0000000141455050;
struct Key_141454D20
{
    Key_141454D20(const Name_141455460* pName, const sub_0000000141455050* pTree, int nKind);   // 0x0000000141455460
    // iblis: differs the constructor written as one, so that the key ends with its destructor

    String_141454520 tName;                 // 0x00
    Shared_141454520 tOwner;                // 0x28
    unsigned long long q38;                 // 0x38
    Optional_141454520<String_141454520> t40;   // 0x40
    Optional_141454520<unsigned long long> t70; // 0x70
};

struct Clock_14146B900;
struct Metric_141480210;
struct Source_14146B900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual Shared_141454520 GetClock();
};
Shared_141454520 sub_000000014146C490(const Name_141455460& tName, const sub_0000000141455050& tTags, int nKind, unsigned long long nGranularity, const Shared_141454520& tClock);   // 0x000000014146C490
struct Cache_141454520
{
    void* p00;                                  // 0x00
    unsigned int nGranularity;                  // 0x08
    char a0C[0x3c];
    Source_14146B900* pSource;                  // 0x48

    Shared_141454520 sub_0000000141452C80(const String_1400357E0& tName, const sub_0000000141455050& tTags, int nKind);
};
__forceinline void Log(const char* szMessage)
{
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, szMessage);
}
// Makes the metrics with this name and these tags; nothing when the name is empty or the kind is one of the caller's own.
// 0x0000000141452C80
Shared_141454520 Cache_141454520::sub_0000000141452C80(const String_1400357E0& tName, const sub_0000000141455050& tTags, int nKind)
{
    if (tName.nSize == 0)
    {
        Log("NullArgumentException: 'key' may not by null or empty.");
        return Shared_141454520();
    }
    if (nKind == 0)
    {
        Log("ArgumentException: 'kind' AGGREGATE_CUSTOM metrics must be added via Attach.");
        return Shared_141454520();
    }
    const Name_141455460& tKey = reinterpret_cast<const Name_141455460&>(tName);
    const unsigned long long n = nGranularity;
    const Shared_141454520 tClock(pSource->GetClock());
    Shared_141454520 tMetric;
    tMetric = sub_000000014146C490(tKey, tTags, nKind, n, tClock);
    if (!tMetric.pObject && sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "Failed to create metrics for '%s'.", reinterpret_cast<Owner_14146CD00&&>(static_cast<Key_141454D20&&>(Key_141454D20(&tKey, &tTags, nKind))).sub_000000014146CD00().pData);
    return tMetric;
}

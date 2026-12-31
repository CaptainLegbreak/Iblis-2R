// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);

struct Key_141454D20;
struct Node_141454D20;
struct Iterator_141454D20
{
    Node_141454D20* pNode;        // 0x00
    Node_141454D20** ppBucket;    // 0x08
    Node_141454D20** ppEnd;       // 0x10
};
struct Map_141454D20
{
    unsigned long long nBuckets;      // 0x00
    Node_141454D20** ppBuckets;       // 0x08

    Iterator_141454D20 Find(const Key_141454D20* pKey);   // 0x0000000141454D20
};
struct Iterator_141454DE0
{
    Node_141454D20* pNode;        // 0x00
    Node_141454D20** ppBucket;    // 0x08
    Node_141454D20** ppEnd;       // 0x10
};
struct Handle_14089E520;
struct Map_141454DE0
{
    Handle_14089E520& sub_0000000141454BD0(const Key_141454D20& tKey);   // 0x0000000141454BD0
    void Erase(Iterator_141454DE0* pNext, Iterator_141454DE0 tWhere);   // 0x0000000141454DE0
    // iblis: differs the result pointer is written out, because it lands in the caller's own iterator; the place is taken by value, as the caller's aligned copy shows
};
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

struct Key_141454D20
{
    String_141454520 tName;                 // 0x00
    Shared_141454520 tOwner;                // 0x28
    unsigned long long q38;                 // 0x38
    Optional_141454520<String_141454520> t40;   // 0x40
    Optional_141454520<unsigned long long> t70; // 0x70
};

struct Resource_141454520
{
    virtual void Slot0();
    virtual Key_141454D20 GetKey();
    virtual unsigned long long GetGranularity();
};
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
};

struct Node_141454D20
{
    char pad00[0x88];
    Resource_141454520* pResource;          // 0x88
};

struct Cache_141454520
{
    char pad00[8];
    unsigned int nGranularity;              // 0x08
    char pad0C[0x5C];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_141454D20 tMap;                     // 0x70

    bool sub_00000001414542E0(const Handle_14089E520& tResource);
};
struct Lock_1414542E0
{
    _RTL_SRWLOCK_STUB* p;
    explicit Lock_1414542E0(_RTL_SRWLOCK_STUB& r) { AcquireSRWLockExclusive(&r); p = &r; }
    ~Lock_1414542E0() { ReleaseSRWLockExclusive(p); }
};

// Puts a resource in the cache under its key; says whether it did: its granularity has to be the cache's, and the key new.
// 0x00000001414542E0
bool Cache_141454520::sub_00000001414542E0(const Handle_14089E520& tResource)
{
    Resource_141454520* const &pResource = (Resource_141454520* const&)tResource.pObject;
    if (pResource->GetGranularity() != nGranularity)
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "The granularity of the metrics should be %llu", nGranularity);
        return false;
    }
    Lock_1414542E0 tGuard(tLock);
    Key_141454D20 tKey(pResource->GetKey());
    const Iterator_141454D20 tIt = tMap.Find(&tKey);
    if (tIt.pNode)
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "Metrics with the same identity '%s' already exists.", reinterpret_cast<Owner_14146CD00&>(tKey).sub_000000014146CD00().pData);
        return false;
    }
    reinterpret_cast<Map_141454DE0*>(&tMap)->sub_0000000141454BD0(tKey) = tResource;
    return true;
}

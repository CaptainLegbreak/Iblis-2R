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
struct Map_141454DE0
{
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
};

struct Node_141454D20
{
    char pad00[0x88];
    Resource_141454520* pResource;          // 0x88
};

struct Cache_141454520
{
    char pad00[0x68];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_141454D20 tMap;                     // 0x70

    Iterator_141454D20 Find(const Key_141454D20& tKey) { return tMap.Find(&tKey); }
    bool sub_0000000141454520(Resource_141454520* const& pResource);
};

// Takes the resource out of the cache if it is the one registered under its key; says whether it was.
// 0x0000000141454520
bool Cache_141454520::sub_0000000141454520(Resource_141454520* const& pResource)
{
    AcquireSRWLockExclusive(&tLock);
    Iterator_141454D20 tIt = Find(pResource->GetKey());
    bool bFound;
    if (tIt.pNode && tIt.pNode->pResource == pResource)
    {
        Iterator_141454DE0& rWhere = reinterpret_cast<Iterator_141454DE0&>(tIt);
        reinterpret_cast<Map_141454DE0*>(&tMap)->Erase(&rWhere, rWhere);
        bFound = true;
    }
    else
    {
        if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "Could not find the metrics to detach.");
        bFound = false;
    }
    ReleaseSRWLockExclusive(&tLock);
    return bFound;
}

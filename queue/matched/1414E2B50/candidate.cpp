// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);

struct Key_1414E3350;
struct Node_1414E3350;
struct Iterator_1414E3350
{
    Node_1414E3350* pNode;        // 0x00
    Node_1414E3350** ppBucket;    // 0x08
    Node_1414E3350** ppEnd;       // 0x10
};
struct Map_1414E3350
{
    unsigned long long nBuckets;      // 0x00
    Node_1414E3350** ppBuckets;       // 0x08

    Iterator_1414E3350 Find(const Key_1414E3350* pKey);   // 0x00000001414E3350
};
struct Iterator_1414E3410
{
    Node_1414E3350* pNode;        // 0x00
    Node_1414E3350** ppBucket;    // 0x08
    Node_1414E3350** ppEnd;       // 0x10
};
struct Map_1414E3410
{
    void Erase(Iterator_1414E3410* pNext, Iterator_1414E3410 tWhere);   // 0x00000001414E3410
    // iblis: differs the result pointer is written out, because it lands in the caller's own iterator; the place is taken by value, as the caller's aligned copy shows
};
int sub_00000001414DDBA0();   // 0x00000001414DDBA0
void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1414E2B50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct String_1414E2B50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[0x10];                     // 0x18

    ~String_1414E2B50()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Shared_1414E2B50
{
    void* pObject;                          // 0x00
    RefCount_1414E2B50* pRep;               // 0x08

    ~Shared_1414E2B50()
    {
        RefCount_1414E2B50* pRepCopy = pRep;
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

template <class T> struct Optional_1414E2B50
{
    union { T tValue; };
    bool bHasValue;

    ~Optional_1414E2B50()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Key_1414E3350
{
    String_1414E2B50 tName;                 // 0x00
    Shared_1414E2B50 tOwner;                // 0x28
    unsigned long long q38;                 // 0x38
    Optional_1414E2B50<String_1414E2B50> t40;   // 0x40
    Optional_1414E2B50<unsigned long long> t70; // 0x70
};

struct Resource_1414E2B50
{
    virtual void Slot0();
    virtual Key_1414E3350 GetKey();
};

struct Node_1414E3350
{
    char pad00[0x88];
    Resource_1414E2B50* pResource;          // 0x88
};

struct Cache_1414E2B50
{
    char pad00[0x68];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_1414E3350 tMap;                     // 0x70

    Iterator_1414E3350 Find(const Key_1414E3350& tKey) { return tMap.Find(&tKey); }
    bool sub_00000001414E2B50(Resource_1414E2B50* const& pResource);
};

// Takes the resource out of the cache if it is the one registered under its key; says whether it was.
// 0x00000001414E2B50
bool Cache_1414E2B50::sub_00000001414E2B50(Resource_1414E2B50* const& pResource)
{
    AcquireSRWLockExclusive(&tLock);
    Iterator_1414E3350 tIt = Find(pResource->GetKey());
    bool bFound;
    if (tIt.pNode && tIt.pNode->pResource == pResource)
    {
        Iterator_1414E3410& rWhere = reinterpret_cast<Iterator_1414E3410&>(tIt);
        reinterpret_cast<Map_1414E3410*>(&tMap)->Erase(&rWhere, rWhere);
        bFound = true;
    }
    else
    {
        if (sub_00000001414DDBA0() && sub_00000001414DDBA0() <= 4)
            sub_0000000140BD1C10("Telemetry", 4, "<>", 0, "Could not find the metrics to detach.");
        bFound = false;
    }
    ReleaseSRWLockExclusive(&tLock);
    return bFound;
}

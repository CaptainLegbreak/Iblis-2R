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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1414E2D00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct String_1414E2D00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[0x10];                     // 0x18

    ~String_1414E2D00()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Shared_1414E2D00
{
    void* pObject;                          // 0x00
    RefCount_1414E2D00* pRep;               // 0x08

    ~Shared_1414E2D00()
    {
        RefCount_1414E2D00* pRepCopy = pRep;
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

template <class T> struct Optional_1414E2D00
{
    union { T tValue; };
    bool bHasValue;

    ~Optional_1414E2D00()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Key_1414E3350
{
    String_1414E2D00 tName;                 // 0x00
    Shared_1414E2D00 tOwner;                // 0x28
    unsigned long long q38;                 // 0x38
    Optional_1414E2D00<String_1414E2D00> t40;   // 0x40
    Optional_1414E2D00<unsigned long long> t70; // 0x70
};

struct Resource_1414E2D00
{
    virtual void Slot0();
    virtual Key_1414E3350 GetKey();
};

struct Node_1414E3350
{
    char pad00[0x88];
    Resource_1414E2D00* pResource;          // 0x88
};

struct Cache_1414E2D00
{
    char pad00[0x68];
    _RTL_SRWLOCK_STUB tLock;                // 0x68
    Map_1414E3350 tMap;                     // 0x70

    Iterator_1414E3350 Find(const Key_1414E3350& tKey) { return tMap.Find(&tKey); }
    bool sub_00000001414E2D00(Resource_1414E2D00* const& pResource);
};

// Whether the resource registered under this resource's key is this very one.
// 0x00000001414E2D00
bool Cache_1414E2D00::sub_00000001414E2D00(Resource_1414E2D00* const& pResource)
{
    AcquireSRWLockExclusive(&tLock);
    Iterator_1414E3350 tIt = Find(pResource->GetKey());
    bool bSame = tIt.pNode && tIt.pNode->pResource == pResource;
    ReleaseSRWLockExclusive(&tLock);
    return bSame;
}

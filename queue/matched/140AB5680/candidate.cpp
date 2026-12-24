struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IFree_140AB5680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140AB5A10
{
    virtual void Unknown0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

struct ListNode_140AB5A10
{
    ListNode_140AB5A10* pNext;              // 0x00
    ListNode_140AB5A10* pPrev;              // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Entry_140AB5A10
{
    char unk0x00[0x10];
    RefCounted_140AB5A10* pValue;           // 0x10
    ListNode_140AB5A10 tNode;               // 0x18
};

struct HashMap_140AB5A10
{
    int* pBuckets;                          // 0x00
    Entry_140AB5A10* pEntries;              // 0x08
    void* pExtra;                           // 0x10
    struct IFree_140AB5680* pAllocator;     // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nEntryCount;               // 0x24

    void Clear();   // 0x0000000140AB5A10
};


// An intrusive circular list head; clearing it makes every node point at itself.
struct ListHead_140AB5680
{
    ListHead_140AB5680* pNext;
    ListHead_140AB5680* pPrev;

    void Reset()
    {
        for (ListHead_140AB5680* p = pNext; p != this;)
        {
            ListHead_140AB5680* pNextNode = p->pNext;
            p->pNext = p;
            p->pPrev = p;
            p = pNextNode;
        }
        pNext = this;
        pPrev = this;
    }
    void ResetReverse()
    {
        for (ListHead_140AB5680* p = pNext; p != this;)
        {
            ListHead_140AB5680* pNextNode = p->pNext;
            p->pNext = p;
            p->pPrev = p;
            p = pNextNode;
        }
        pPrev = this;
        pNext = this;
    }
};

struct Cache_140AB5680
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char pad8[8];
    ListHead_140AB5680 tList;               // 0x10
    HashMap_140AB5A10 tMap;                 // 0x20
};

// Clears the cache under its lock, then destroys the map (clear again, free its three arrays) and resets the list.
// 0x0000000140AB5680
void sub_0000000140AB5680(Cache_140AB5680* pCache)
{
    AcquireSRWLockExclusive(&pCache->tLock);
    pCache->tList.Reset();
    pCache->tMap.Clear();
    ReleaseSRWLockExclusive(&pCache->tLock);
    HashMap_140AB5A10* pMap = &pCache->tMap;
    pMap->Clear();
    pMap->pAllocator->Free(pMap->pBuckets);
    pMap->pAllocator->Free(pMap->pEntries);
    pMap->pAllocator->Free(pMap->pExtra);
    pCache->tList.ResetReverse();
}

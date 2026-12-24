#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_140AB87C0
{
    virtual void* Alloc0(unsigned long long nSize) = 0;
    virtual void* Alloc1(unsigned long long nSize) = 0;
    virtual void* Realloc(void* pMemory, unsigned long long nSize) = 0;
    virtual void* Alloc3(unsigned long long nSize) = 0;
    virtual void Free(void* pMemory) = 0;
};

// The table of shared entries (cleared by 0x140AB98C0).
struct Table_140AB98C0
{
    int* pBuckets;                          // +0x00
    void* pEntries;                         // +0x08
    void* pKeys;                            // +0x10
    IAllocator_140AB87C0* pAlloc;           // +0x18
    unsigned int nBuckets;                  // +0x20
    unsigned int nEntries;                  // +0x24
};
void sub_0000000140AB98C0(Table_140AB98C0* pTable);   // 0x0000000140AB98C0

// The small open-addressed table (destroyed by 0x140AB9950).
struct Table_140AB9950
{
    int* pIndex;                            // +0x00
    void* pEntries;                         // +0x08
    void* pKeys;                            // +0x10
    IAllocator_140AB87C0* pAlloc;           // +0x18
    unsigned nIndexCount;                   // +0x20
    unsigned nUsed;                         // +0x24

    void Clear()
    {
        if (pIndex)
        {
            for (unsigned i = 0; i < nIndexCount; ++i)
                pIndex[i] = -1;
        }
        nUsed = 0;
    }
};
void sub_0000000140AB9950(Table_140AB9950* pTable);   // 0x0000000140AB9950

struct RefCounted_140AB87C0
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;                         // 0x08
};

struct Object_140AB87C0
{
    void* pVtbl;                            // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    RefCounted_140AB87C0* pShared;          // 0x10
    Table_140AB98C0 tEntries;               // 0x18
    Table_140AB9950 tIndex;                 // 0x48

    void Clear();
};

inline void ClearUnlocked_140AB87C0(Object_140AB87C0* pThis)
{
    sub_0000000140AB98C0(&pThis->tEntries);
    pThis->tIndex.Clear();
    RefCounted_140AB87C0* pShared = pThis->pShared;
    if (pShared)
    {
        pThis->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
            pShared->Destroy();
    }
}

// Destructor: clears everything under the lock, then destroys the index table, the entry table (clear, then its
// three arrays) and the shared reference.
// 0x0000000140AB87C0
void sub_0000000140AB87C0(Object_140AB87C0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    ClearUnlocked_140AB87C0(pThis);
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_0000000140AB9950(&pThis->tIndex);
    sub_0000000140AB98C0(&pThis->tEntries);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pBuckets);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pEntries);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pKeys);
    RefCounted_140AB87C0* pShared = pThis->pShared;
    if (pShared)
    {
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) - 1 == 0)
            pShared->Destroy();
    }
}

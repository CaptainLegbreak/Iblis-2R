#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_140B32780
{
    virtual void* Alloc0(unsigned long long nSize) = 0;
    virtual void* Alloc1(unsigned long long nSize) = 0;
    virtual void* Realloc(void* pMemory, unsigned long long nSize) = 0;
    virtual void* Alloc3(unsigned long long nSize) = 0;
    virtual void Free(void* pMemory) = 0;
};

// The table of shared entries (cleared by 0x140B33880).
struct Table_140B33880
{
    int* pBuckets;                          // +0x00
    void* pEntries;                         // +0x08
    void* pKeys;                            // +0x10
    IAllocator_140B32780* pAlloc;           // +0x18
    unsigned int nBuckets;                  // +0x20
    unsigned int nEntries;                  // +0x24
};
void sub_0000000140B33880(Table_140B33880* pTable);   // 0x0000000140B33880

// The small open-addressed table (destroyed by 0x140B33910).
struct Table_140B33910
{
    int* pIndex;                            // +0x00
    void* pEntries;                         // +0x08
    void* pKeys;                            // +0x10
    IAllocator_140B32780* pAlloc;           // +0x18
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
void sub_0000000140B33910(Table_140B33910* pTable);   // 0x0000000140B33910

struct RefCounted_140B32780
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;                         // 0x08
};

struct Object_140B32780
{
    void* pVtbl;                            // 0x00
    _RTL_SRWLOCK tLock;                     // 0x08
    RefCounted_140B32780* pShared;          // 0x10
    Table_140B33880 tEntries;               // 0x18
    Table_140B33910 tIndex;                 // 0x48

    void Clear();
};

inline void ClearUnlocked_140B32780(Object_140B32780* pThis)
{
    sub_0000000140B33880(&pThis->tEntries);
    pThis->tIndex.Clear();
    RefCounted_140B32780* pShared = pThis->pShared;
    if (pShared)
    {
        pThis->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
            pShared->Destroy();
    }
}

// Destructor: clears everything under the lock, then destroys the index table, the entry table (clear, then its
// three arrays) and the shared reference.
// 0x0000000140B32780
void sub_0000000140B32780(Object_140B32780* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    ClearUnlocked_140B32780(pThis);
    ReleaseSRWLockExclusive(&pThis->tLock);
    sub_0000000140B33910(&pThis->tIndex);
    sub_0000000140B33880(&pThis->tEntries);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pBuckets);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pEntries);
    pThis->tEntries.pAlloc->Free(pThis->tEntries.pKeys);
    RefCounted_140B32780* pShared = pThis->pShared;
    if (pShared)
    {
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) - 1 == 0)
            pShared->Destroy();
    }
}

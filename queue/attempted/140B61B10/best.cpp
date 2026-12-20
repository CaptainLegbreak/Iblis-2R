#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A reference-counted resource; slot 1 destroys it when the last reference goes.
struct Resource_140B61B10
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                // 0x08
    char aUnknown0C[0x0C];
    void* pHandle;                      // 0x18
};

struct ResourceRef_140B61B10
{
    Resource_140B61B10* pResource;

    ResourceRef_140B61B10(const ResourceRef_140B61B10& tOther) : pResource(tOther.pResource)
    {
        if (pResource)
            _InterlockedIncrement(&pResource->nRefs);
    }
    ~ResourceRef_140B61B10()
    {
        Resource_140B61B10* p = pResource;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// A cached block: a range of a resource.
struct Block_140B61B10
{
    char aUnknown00[8];
    void* pHandle;                      // 0x08
    unsigned long long nOffset;         // 0x10
    char aUnknown18[0x10];
    unsigned int nUnknown28;            // 0x28
    bool bUsed;                         // 0x2C
    bool bStale;                        // 0x2D
    bool bInFlight;                     // 0x2E
    char aUnknown2F[0x41];
};

struct Pool_140B61B10
{
    char aUnknown00[8];
    unsigned int nBlocks;               // 0x08
    unsigned int nBlockSize;            // 0x0C
    _RTL_SRWLOCK tLock;                 // 0x10
    char aUnknown18[0x10];
    Block_140B61B10* pBlocks;           // 0x28
};

struct Cache_140B61B10
{
    char aUnknown00[0x30];
    Pool_140B61B10* pPool;              // 0x30
};

// Drops every cached block of the resource that overlaps [nOffset, nOffset + nSize); a block still in flight is
// marked stale instead.
// 0x0000000140B61B10
void sub_0000000140B61B10(Cache_140B61B10* pCache, ResourceRef_140B61B10 tResource, unsigned long long nOffset, unsigned int nSize)
{
    Pool_140B61B10* pPool = pCache->pPool;
    if (pPool)
    {
    void* pHandle = tResource.pResource->pHandle;
    AcquireSRWLockExclusive(&pPool->tLock);
    for (unsigned int i = 0; i < pPool->nBlocks; ++i)
    {
        Block_140B61B10* pBlock = &pPool->pBlocks[i];
        if (pBlock->bUsed && pBlock->pHandle == pHandle && pBlock->nOffset < nOffset + nSize
            && pBlock->nOffset + pPool->nBlockSize > nOffset)
        {
            if (pBlock->bInFlight)
            {
                pBlock->bStale = true;
            }
            else
            {
                pBlock->pHandle = nullptr;
                pBlock->nOffset = 0;
                pBlock->nUnknown28 = 0;
                pBlock->bUsed = false;
            }
        }
    }
    ReleaseSRWLockExclusive(&pPool->tLock);
    }
}

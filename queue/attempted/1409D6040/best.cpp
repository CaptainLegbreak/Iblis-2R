#include <cstring>
// The allocator callbacks a context carries.
struct Allocator_1409D6040
{
    void* pUnk00;
    void* (*pfnAlloc)(Allocator_1409D6040* pAllocator, unsigned int nSize);
    void (*pfnFree)(Allocator_1409D6040* pAllocator, void* pMemory);
    void* (*pfnRealloc)(Allocator_1409D6040* pAllocator, unsigned int nOldSize, unsigned int nNewSize, void* pMemory);
};

// 32-byte entries.
struct Entry_1409D6040
{
    unsigned long long a[4];
};

struct Context_1409D6040
{
    Allocator_1409D6040* pAllocator;        // 0x00
    char aUnk08[8];
    unsigned int nCapacity;                 // 0x10
    char aUnk14[0x3C];
    unsigned int nBase;                     // 0x50
    char aUnk54[4];
    Entry_1409D6040* pEntries;              // 0x58
    char aUnk60[0x38];
    unsigned int nUsed;                     // 0x98
    char aUnk9C[4];
    Entry_1409D6040* pCurrent;              // 0xA0
};

// Makes room for nMore more entries (capacity rounded up to even), zeroing the new ones; 0, or 6 (negative size),
// 10 (too large) or 0x40 (out of memory).
// 0x00000001409D6040
int sub_00000001409D6040(Context_1409D6040* pContext, unsigned int nMore)
{
    unsigned int nNeeded = pContext->nUsed + nMore + pContext->nBase;
    unsigned int nCapacity = pContext->nCapacity;
    Allocator_1409D6040* pAllocator = pContext->pAllocator;
    if (nNeeded <= nCapacity)
        return 0;
    nNeeded = (nNeeded + 1) & ~1u;
    Entry_1409D6040* pEntries = pContext->pEntries;
    int nResult;
    if ((int)nCapacity < 0 || (int)nNeeded < 0)
    {
        nResult = 6;
    }
    else
    {
        if (!nNeeded)
        {
            if (pEntries)
                pAllocator->pfnFree(pAllocator, pEntries);
            pEntries = 0;
        }
        else if ((int)nNeeded > 0x3FFFFFF)
        {
            pContext->pEntries = pEntries;
            return 10;
        }
        else if (!nCapacity)
        {
            pEntries = (Entry_1409D6040*)pAllocator->pfnAlloc(pAllocator, nNeeded * sizeof(Entry_1409D6040));
            if (!pEntries)
            {
                pContext->pEntries = pEntries;
                return 0x40;
            }
        }
        else
        {
            Entry_1409D6040* pNew = (Entry_1409D6040*)pAllocator->pfnRealloc(pAllocator, nCapacity * sizeof(Entry_1409D6040), nNeeded * sizeof(Entry_1409D6040), pEntries);
            if (!pNew)
            {
                pContext->pEntries = pEntries;
                return 0x40;
            }
            pEntries = pNew;
        }
        if ((int)nNeeded > (int)nCapacity)
            memset(pEntries + (int)nCapacity, 0, (int)(nNeeded - nCapacity) * sizeof(Entry_1409D6040));
        pContext->pEntries = pEntries;
        pContext->nCapacity = nNeeded;
        pContext->pCurrent = pEntries + pContext->nBase;
        return 0;
    }
    pContext->pEntries = pEntries;
    return nResult;
}

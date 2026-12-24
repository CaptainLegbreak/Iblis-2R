#include "D2R/Allocator.h"
#include <intrin.h>

// The inlined operator delete.
inline void FreeMemory(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
    {
        pAllocator->Free(pMemory);
    }
}

struct Shared_140B45EC0
{
    void* p00;                              // 0x00
    long nRefs;                             // 0x08
};

// Drops one reference and frees the object when it was the last; returns the references left.
// 0x0000000140B45EC0
long sub_0000000140B45EC0(Shared_140B45EC0* pShared)
{
    long nRefs = _InterlockedExchangeAdd(&pShared->nRefs, -1) - 1;
    if (nRefs == 0)
    {
        FreeMemory(pShared);
    }

    return nRefs;
}

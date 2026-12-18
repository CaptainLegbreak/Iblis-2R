// 0x0000000140462550  Source/D2Game/Missiles/MissMode.cpp
// An instance of bc::function's storage (package_cache\bc\0.13.9\include\bc\function.h):
// returns the inline buffer when the callable fits it (0x408 bytes, 8-byte alignment) and inline storage is allowed,
// Same body as the verified Chronicle instance queue/matched/140231730.
// else a block from the global allocator, tagged in the storage's first word with bit 0.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct MissileFunctionStorage
{
    unsigned long long nTaggedPointer;                 // +0x00
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x0000000140462550
void* sub_0000000140462550(MissileFunctionStorage* pStorage, size_t nSize, size_t nAlign, bool bAllowInline)
{
#line 1001 "package_cache\\bc\\0.13.9\\include\\bc\\function.h"
    D2_ASSERT(nAlign <= 0x10);

    if (bAllowInline && nSize <= 0x408 && nAlign <= 8)
    {
        return pStorage;
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    void* pBlock = pfAlloc(pAllocator, nSize, 0x10);
    if (pBlock == pStorage)
    {
        return pBlock;
    }

#line 1022 "package_cache\\bc\\0.13.9\\include\\bc\\function.h"
    D2_ASSERT(!(reinterpret_cast<size_t>(pBlock) & 1));
    pStorage->nTaggedPointer = reinterpret_cast<size_t>(pBlock) | 1;
    return pBlock;
}

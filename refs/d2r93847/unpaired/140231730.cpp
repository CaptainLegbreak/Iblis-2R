// 0x0000000140231730  Source/D2Client/UI/ChronicleCommon.cpp
// D2R-only (Chronicle), an instance of bc::function's storage (package_cache\bc\0.13.9\include\bc\function.h):
// returns the inline buffer when the callable fits it (0x28 bytes, 8-byte alignment) and inline storage is allowed,
// else a block from the global allocator, tagged in the storage's first word with bit 0.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct ChronicleAllocator;

struct ChronicleAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(ChronicleAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
};

struct ChronicleAllocator
{
    const ChronicleAllocatorVTable* pVTable;
};

struct ChronicleFunctionStorage
{
    unsigned long long nTaggedPointer;                 // +0x00
};

ChronicleAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x0000000140231730
void* sub_0000000140231730_AllocateStorage(ChronicleFunctionStorage* pStorage, size_t nSize, size_t nAlign, bool bAllowInline)
{
#line 1001 "package_cache\\bc\\0.13.9\\include\\bc\\function.h"
    D2_ASSERT(nAlign <= 0x10);

    if (bAllowInline && nSize <= 0x28 && nAlign <= 8)
    {
        return pStorage;
    }

    ChronicleAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(ChronicleAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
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

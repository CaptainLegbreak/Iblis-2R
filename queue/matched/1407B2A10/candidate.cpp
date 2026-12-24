#include <string.h>

// 0x00000001407B2A10  sets up a fixed-size block pool over a buffer (allocating one from the process allocator
// when none is given), zeroes it, and links every block into the free list.

struct sub_00000001407B2A10_Allocator;
typedef void* (*sub_00000001407B2A10_AllocFn)(sub_00000001407B2A10_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001407B2A10_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001407B2A10_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001407B2A10_Allocator
{
    sub_00000001407B2A10_AllocatorVtbl* pVtbl;
};

sub_00000001407B2A10_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct BlockPool_1407B2A10
{
    void* pFreeHead;            // 0x00
    BlockPool_1407B2A10* pSelf; // 0x08
    char* pBuffer;              // 0x10
    void* pUnk18;               // 0x18
    void* pUnk20;               // 0x20
    void* pUnk28;               // 0x28
    unsigned char bActive;      // 0x30
    char* pStorage;             // 0x38
    void* pUnk40;               // 0x40
    void* pUnk48;               // 0x48
    unsigned int nBlocks;       // 0x50
    unsigned int nBytes;        // 0x54
    unsigned char nMultiple;    // 0x58
};

// 0x00000001407B2A10
BlockPool_1407B2A10* sub_00000001407B2A10(BlockPool_1407B2A10* pPool, int nBlockSize, unsigned char nMultiple, unsigned int nBytes, char* pBuffer)
{
    pPool->pFreeHead = 0;
    pPool->pSelf = pPool;
    pPool->pBuffer = pBuffer;
    pPool->pUnk28 = 0;
    pPool->pUnk20 = 0;
    pPool->pUnk18 = 0;
    pPool->bActive = 1;
    pPool->pStorage = pBuffer;
    pPool->nBytes = nBytes;
    pPool->nMultiple = nMultiple;
    pPool->pUnk40 = 0;
    pPool->pUnk48 = 0;
    if (!pBuffer)
    {
        sub_00000001407B2A10_Allocator* pAllocator = sub_0000000140B3AC60();
        sub_00000001407B2A10_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pPool->pStorage = (char*)pfnAlloc(pAllocator, pPool->nBytes, 0x10);
        pBuffer = pPool->pStorage;
    }
    pPool->pBuffer = pBuffer;
    memset(pBuffer, 0, pPool->nBytes);
    unsigned int nStride = pPool->nMultiple * nBlockSize;
    pPool->nBlocks = pPool->nBytes / nStride;
    char* pBlock = pPool->pStorage;
    for (unsigned int i = 0; i < pPool->nBlocks - 1; ++i)
    {
        char* pNext = pBlock + nStride;
        *(char**)pBlock = pNext;
        pBlock = pNext;
    }
    pPool->pFreeHead = pPool->pStorage;
    return pPool;
}

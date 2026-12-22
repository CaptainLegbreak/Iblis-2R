#include <string.h>

struct Allocator_140A127B0
{
    void* pUser;                                                    // 0x00
    void* (*pfnAlloc)(Allocator_140A127B0* pAllocator, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_140A127B0* pAllocator, void* pMemory);  // 0x10
};

struct Buffers_140A127B0
{
    Allocator_140A127B0* pAllocator;    // 0x00
    union
    {
        void* p08;                      // 0x08
        struct
        {
            unsigned short nCount;      // 0x08
            unsigned short nUsed;       // 0x0A
        };
    };
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

void sub_0000000140A127B0(Buffers_140A127B0* pBuffers);   // 0x0000000140A127B0

// Sets up the five buffers for nCount entries through the allocator (three of 8-byte slots and one of bytes, all
// cleared); on a failed allocation frees what it has and returns 0x40, otherwise 0.
// 0x0000000140A12850
int sub_0000000140A12850(Allocator_140A127B0* pAllocator, unsigned short nCount, void* pUnused, Buffers_140A127B0* pBuffers)
{
    pBuffers->p08 = 0;
    pBuffers->p10 = 0;
    pBuffers->p18 = 0;
    pBuffers->p20 = 0;
    pBuffers->p28 = 0;
    pBuffers->p30 = 0;
    pBuffers->pAllocator = pAllocator;
    unsigned int n = nCount;
    unsigned char* pBytes = 0;
    if (n)
    {
        void* p = pAllocator->pfnAlloc(pAllocator, n * 8);
        pBuffers->p10 = p;
        if (!p)
        {
            sub_0000000140A127B0(pBuffers);
            return 0x40;
        }
        memset(p, 0, n * 8);
        p = pAllocator->pfnAlloc(pAllocator, n * 8);
        pBuffers->p18 = p;
        if (!p)
        {
            sub_0000000140A127B0(pBuffers);
            return 0x40;
        }
        memset(p, 0, n * 8);
        p = pAllocator->pfnAlloc(pAllocator, n * 8);
        pBuffers->p20 = p;
        if (!p)
        {
            sub_0000000140A127B0(pBuffers);
            return 0x40;
        }
        memset(p, 0, n * 8);
        pBytes = (unsigned char*)pAllocator->pfnAlloc(pAllocator, n);
        pBuffers->p28 = pBytes;
        if (!pBytes)
        {
            sub_0000000140A127B0(pBuffers);
            return 0x40;
        }
        memset(pBytes, 0, n);
    }
    pBuffers->p28 = pBytes;
    pBuffers->p30 = 0;
    pBuffers->nCount = nCount;
    pBuffers->nUsed = 0;
    return 0;
}

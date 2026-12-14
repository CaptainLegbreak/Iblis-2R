extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct sub_000000014002CC70_Allocator;
typedef void* (*sub_000000014002CC70_AllocFn)(sub_000000014002CC70_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;                          // 0x00
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002CC70_Allocator
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};
sub_000000014002CC70_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Buffer_1405199D0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};

// Constructs the buffer as an owned copy of the bytes in [pFirst, pLast).
// 0x00000001405199D0
Buffer_1405199D0* sub_00000001405199D0(Buffer_1405199D0* pThis, const char* pFirst, const char* pLast)
{
    pThis->pData = nullptr;
    pThis->nCount = 0;
    pThis->nCapacity = 0;
    unsigned long long nSize = pLast - pFirst;
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    pThis->pData = pfnAlloc(pAllocator, nSize, 0x10);
    pThis->nCapacity = nSize & 0x7FFFFFFFFFFFFFFF;
    memcpy(pThis->pData, pFirst, nSize);
    pThis->nCount = nSize;
    return pThis;
}

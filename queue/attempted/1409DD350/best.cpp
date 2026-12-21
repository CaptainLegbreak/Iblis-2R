// 0x00000001409DD350  initialises a table object: clears it, records its settings and context, and allocates a
// zeroed array of nCount pointers through the context's allocator callbacks. Returns 0, or 6 for a negative count,
// 10 for a count too large to size and 0x40 when the allocation fails (the array pointer is left null).

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Allocator_1409DD350
{
    void* pUser;                                                                    // 0x00
    void* (*pfnAlloc)(Allocator_1409DD350* pAllocator, unsigned int nSize);          // 0x08
    void (*pfnFree)(Allocator_1409DD350* pAllocator, void* pMemory);                 // 0x10
};

struct Context_1409DD350
{
    Allocator_1409DD350* pAllocator;    // 0x00
};

struct Table_1409DD350
{
    Context_1409DD350* pContext;        // 0x00
    unsigned long long n08;             // 0x08
    unsigned long long n10;             // 0x10
    unsigned long long n18;             // 0x18
    void** ppArray;                     // 0x20
    void** ppSlots;                     // 0x28
    int nSlots;                         // 0x30
    int nKind;                          // 0x34
    void* pSource;                      // 0x38
    unsigned short nFirst;              // 0x40
    unsigned short nSecond;             // 0x42
    int n44;                            // 0x44
};

static inline void* AllocZeroed_1409DD350(Allocator_1409DD350* pAllocator, int nBytes)
{
    void* pMemory = pAllocator->pfnAlloc(pAllocator, nBytes);
    if (!pMemory)
        return nullptr;
    memset(pMemory, 0, nBytes);
    return pMemory;
}

// 0x00000001409DD350
int sub_00000001409DD350(Table_1409DD350* pThis, int nKind, void* pSource, Context_1409DD350* pContext, int nCount, unsigned short nFirst, unsigned short nSecond)
{
    Allocator_1409DD350* pAllocator = pContext->pAllocator;
    memset(pThis, 0, sizeof(*pThis));
    pThis->nFirst = nFirst;
    pThis->nSecond = nSecond;
    pThis->nKind = nKind;
    pThis->pSource = pSource;
    pThis->pContext = pContext;
    int nResult;
    void** ppSlots;
    if (nCount < 0)
        goto BadCount;
    if (nCount == 0)
        ppSlots = nullptr;
    else
    {
        if (nCount > 0x0FFFFFFF)
        {
            nResult = 10;
            goto Fail;
        }
        pThis->ppArray = (void**)AllocZeroed_1409DD350(pAllocator, nCount * 8);
        if (!pThis->ppArray)
        {
            nResult = 0x40;
            goto Fail;
        }
        ppSlots = pThis->ppArray;
    }
    pThis->nSlots = nCount;
    pThis->ppSlots = ppSlots;
    return 0;
BadCount:
    nResult = 6;
Fail:
    pThis->ppArray = nullptr;
    return nResult;
}

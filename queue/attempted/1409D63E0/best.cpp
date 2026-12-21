// 0x00000001409D63E0  creates a reader object through the caller's allocator callbacks: checks its arguments
// (0x21 without a context, 6 without a description), allocates 0x48 bytes (0x40 when that fails), clears the
// object and initialises it from the description; a description without its valid bit frees the object again
// and reports 6. The new object, or null, goes to *ppOut.

struct Allocator_1409D63E0
{
    void* pUser;                                                            // 0x00
    void* (*pfnAlloc)(Allocator_1409D63E0* pAllocator, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_1409D63E0* pAllocator, void* pMemory);              // 0x10
};

struct Context_1409D63E0
{
    Allocator_1409D63E0* pAllocator;    // 0x00
};

struct Desc_1409D63E0
{
    unsigned char nFlags;               // 0x00
    char aUnk01[0x07];
    const void* pData;                  // 0x08
    unsigned int nSize;                 // 0x10
};

struct Reader_1409D63E0
{
    const void* pData;                  // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nPosition;             // 0x0C
    unsigned long long n10;             // 0x10
    unsigned long long n18;             // 0x18
    unsigned long long n20;             // 0x20
    unsigned long long n28;             // 0x28
    Allocator_1409D63E0* pAllocator;    // 0x30
    unsigned long long n38;             // 0x38
    unsigned long long n40;             // 0x40
};

static inline int Init_1409D63E0(Reader_1409D63E0* pReader, const Desc_1409D63E0* pDesc)
{
    if (!(pDesc->nFlags & 1))
        return 6;
    pReader->pData = pDesc->pData;
    pReader->nSize = pDesc->nSize;
    pReader->nPosition = 0;
    pReader->n38 = 0;
    pReader->n20 = 0;
    pReader->n28 = 0;
    return 0;
}

// 0x00000001409D63E0
int sub_00000001409D63E0(const Context_1409D63E0* pContext, const Desc_1409D63E0* pDesc, Reader_1409D63E0** ppOut)
{
    *ppOut = nullptr;
    if (!pContext)
        return 0x21;
    if (!pDesc)
        return 6;
    Allocator_1409D63E0* pAllocator = pContext->pAllocator;
    Reader_1409D63E0* pReader = (Reader_1409D63E0*)pAllocator->pfnAlloc(pAllocator, sizeof(Reader_1409D63E0));
    if (!pReader)
        return 0x40;
    Reader_1409D63E0 tNew = {};
    *pReader = tNew;
    pReader->pAllocator = pAllocator;
    int nResult = Init_1409D63E0(pReader, pDesc);
    if (nResult)
    {
        pAllocator->pfnFree(pAllocator, pReader);
        pReader = nullptr;
    }
    *ppOut = pReader;
    return nResult;
}

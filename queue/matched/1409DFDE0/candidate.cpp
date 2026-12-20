// Frees a container's two arrays through the given allocator: each pointer of the first array and the
// data pointer of each 16-byte entry of the second, then the arrays themselves, clearing every pointer.
struct Allocator_1409DFDE0
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void (*pfFree)(Allocator_1409DFDE0* pAllocator, void* pMemory);   // 0x10
};

struct Entry_1409DFDE0
{
    void* p00;                                  // 0x00
    void* pData;                                // 0x08
};

struct Container_1409DFDE0
{
    unsigned int nEntries;                      // 0x00
    Entry_1409DFDE0* pEntries;                  // 0x08
    unsigned int n10;                           // 0x10
    unsigned int nItems;                        // 0x14
    void** ppItems;                             // 0x18
};

#define FREE_AND_CLEAR(pAllocator, p) \
    do { if (p) (pAllocator)->pfFree((pAllocator), (p)); (p) = nullptr; } while (0)

// 0x00000001409DFDE0
void sub_00000001409DFDE0(Container_1409DFDE0* pContainer, Allocator_1409DFDE0* pAllocator)
{
    if (pContainer->ppItems)
    {
        for (unsigned int i = 0; i < pContainer->nItems; ++i)
            FREE_AND_CLEAR(pAllocator, pContainer->ppItems[i]);
    }
    FREE_AND_CLEAR(pAllocator, pContainer->ppItems);

    if (pContainer->pEntries)
    {
        for (unsigned int i = 0; i < pContainer->nEntries; ++i)
            FREE_AND_CLEAR(pAllocator, pContainer->pEntries[i].pData);
    }
    FREE_AND_CLEAR(pAllocator, pContainer->pEntries);
}

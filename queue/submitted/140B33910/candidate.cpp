// 0x0000000140B33910  lane 2r-djd1
// Destroys a small open-addressed table: marks every slot of the index array empty, clears the entry count, then
// hands the index array, the entry array and the key array back to the table's allocator.
struct IAllocator_140B33910
{
    virtual void* Alloc0(unsigned long long nSize) = 0;
    virtual void* Alloc1(unsigned long long nSize) = 0;
    virtual void* Realloc(void* pMemory, unsigned long long nSize) = 0;
    virtual void* Alloc3(unsigned long long nSize) = 0;
    virtual void Free(void* pMemory) = 0;
};

struct Table_140B33910
{
    int* pIndex;                    // +0x00
    void* pEntries;                 // +0x08
    void* pKeys;                    // +0x10
    IAllocator_140B33910* pAlloc;   // +0x18
    unsigned nIndexCount;           // +0x20
    unsigned nUsed;                 // +0x24
};

// 0x0000000140B33910
void sub_0000000140B33910(Table_140B33910* pTable)
{
    if (pTable->pIndex)
    {
        for (unsigned i = 0; i < pTable->nIndexCount; ++i)
            pTable->pIndex[i] = -1;
    }
    pTable->nUsed = 0;
    pTable->pAlloc->Free(pTable->pIndex);
    pTable->pAlloc->Free(pTable->pEntries);
    pTable->pAlloc->Free(pTable->pKeys);
}

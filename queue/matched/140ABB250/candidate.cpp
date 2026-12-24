struct Allocator_140ABB250
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Table_140ABB250
{
    int* pBuckets;                          // 0x00
    int* pNext;                             // 0x08
    int* pValues;                           // 0x10
    Allocator_140ABB250* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    int nCount;                             // 0x24
    unsigned int nCapacity;                 // 0x28
};

// Sets up the table: nBuckets bucket heads all empty (-1), and two arrays of nCapacity entries.
// 0x0000000140ABB250
void sub_0000000140ABB250(Table_140ABB250* pTable, unsigned int nBuckets, unsigned int nCapacity)
{
    if (nBuckets)
    {
        pTable->pBuckets = (int*)pTable->pAllocator->Allocate((unsigned long long)nBuckets * sizeof(int), 16);
        for (unsigned int i = 0; i < nBuckets; ++i)
            pTable->pBuckets[i] = -1;
    }
    if (nCapacity)
    {
        pTable->pNext = (int*)pTable->pAllocator->Allocate((unsigned long long)nCapacity * sizeof(int), 16);
        pTable->pValues = (int*)pTable->pAllocator->Allocate((unsigned long long)nCapacity * sizeof(int), 16);
    }
    pTable->nBuckets = nBuckets;
    pTable->nCapacity = nCapacity;
    pTable->nCount = 0;
}

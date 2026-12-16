struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_0000000140085F80
{
    char* pName;                            // 0x00
    unsigned long long nNameSize;           // 0x08
    long long nNameCapacity;                // 0x10, top bit set when the storage is not owned
    char aRest[0xB8 - 0x18];
};

struct Array_0000000140085F80
{
    Entry_0000000140085F80* pData;          // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the storage is not owned
};

// Frees each entry's name and then the array's own storage (when owned), clearing the storage pointer when it frees it.
// 0x0000000140085F80
void sub_0000000140085F80(Array_0000000140085F80* pArray)
{
    for (Entry_0000000140085F80* pEntry = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nNameCapacity >= 0)
        {
            char* pName = pEntry->pName;
            sub_0000000140BB4BD0()->Free(pName);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        Entry_0000000140085F80* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}

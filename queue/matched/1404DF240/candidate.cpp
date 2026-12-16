// Clears an array of 0x58-byte entries: frees each entry's owned string storage, then sets the count to zero.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_00000001404DF240
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    unsigned char aRest[0x40];              // 0x18
};

struct Array_00000001404DF240
{
    Entry_00000001404DF240* pData;
    unsigned long long nCount;
};

// 0x00000001404DF240
void sub_00000001404DF240(Array_00000001404DF240* pArray)
{
    for (Entry_00000001404DF240* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (p->nCapacity >= 0)
        {
            void* pMemory = p->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    pArray->nCount = 0;
}

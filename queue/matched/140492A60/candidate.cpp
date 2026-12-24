// Clears an array of 0x58-byte entries: frees each entry's owned string storage, then sets the count to zero.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_0000000140492A60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
    unsigned char aRest[0x40];              // 0x18
};

struct Array_0000000140492A60
{
    Entry_0000000140492A60* pData;
    unsigned long long nCount;
};

// 0x0000000140492A60
void sub_0000000140492A60(Array_0000000140492A60* pArray)
{
    for (Entry_0000000140492A60* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (p->nCapacity >= 0)
        {
            void* pMemory = p->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    pArray->nCount = 0;
}

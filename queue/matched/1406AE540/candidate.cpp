struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_1406AE540
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_1406AE540
{
    Inner_1406AE540 tArray;     // 0x00
    char aUnknown18[0x110];
};

struct Array_1406AE540
{
    Entry_1406AE540* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_1406AE540(Inner_1406AE540* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// Frees each entry's inner array and empties the outer array.
// 0x00000001406AE540
void sub_00000001406AE540(Array_1406AE540* pArray)
{
    Entry_1406AE540* pEnd = pArray->pData + pArray->nSize;
    for (Entry_1406AE540* p = pArray->pData; p != pEnd; ++p)
        FreeInner_1406AE540(&p->tArray);
    pArray->nSize = 0;
}

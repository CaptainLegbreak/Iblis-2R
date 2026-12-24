struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_14063ED80
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_14063ED80
{
    Inner_14063ED80 tArray;     // 0x00
    char aUnknown18[0x110];
};

struct Array_14063ED80
{
    Entry_14063ED80* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_14063ED80(Inner_14063ED80* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// Frees each entry's inner array and empties the outer array.
// 0x000000014063ED80
void sub_000000014063ED80(Array_14063ED80* pArray)
{
    Entry_14063ED80* pEnd = pArray->pData + pArray->nSize;
    for (Entry_14063ED80* p = pArray->pData; p != pEnd; ++p)
        FreeInner_14063ED80(&p->tArray);
    pArray->nSize = 0;
}

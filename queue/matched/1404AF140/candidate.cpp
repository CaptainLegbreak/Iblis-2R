struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1404AF140
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_1404AF140
{
    char aUnknown00[0x08];
    Inner_1404AF140 tArray;     // 0x08
    char aUnknown20[0x20];
};

struct Array_1404AF140
{
    Entry_1404AF140* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_1404AF140(Inner_1404AF140* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// Frees each entry's inner array, then the outer array's storage when it owns it.
// 0x00000001404AF140
void sub_00000001404AF140(Array_1404AF140* pArray)
{
    Entry_1404AF140* pEnd = pArray->pData + pArray->nSize;
    for (Entry_1404AF140* p = pArray->pData; p != pEnd; ++p)
        FreeInner_1404AF140(&p->tArray);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}

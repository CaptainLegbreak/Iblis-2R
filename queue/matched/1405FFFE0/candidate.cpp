struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1405FFFE0
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_1405FFFE0
{
    char aUnknown00[0x10];
    Inner_1405FFFE0 tArray;     // 0x10
    char aUnknown28[0x18];
};

struct Array_1405FFFE0
{
    Entry_1405FFFE0* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_1405FFFE0(Inner_1405FFFE0* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// Frees each entry's inner array, then the outer array's storage when it owns it.
// 0x00000001405FFFE0
void sub_00000001405FFFE0(Array_1405FFFE0* pArray)
{
    Entry_1405FFFE0* pEnd = pArray->pData + pArray->nSize;
    for (Entry_1405FFFE0* p = pArray->pData; p != pEnd; ++p)
        FreeInner_1405FFFE0(&p->tArray);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_14066F890
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_14066F890
{
    char aUnknown00[0x10];
    Inner_14066F890 tArray;     // 0x10
    char aUnknown28[0x18];
};

struct Array_14066F890
{
    Entry_14066F890* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_14066F890(Inner_14066F890* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// Frees each entry's inner array, then the outer array's storage when it owns it.
// 0x000000014066F890
void sub_000000014066F890(Array_14066F890* pArray)
{
    Entry_14066F890* pEnd = pArray->pData + pArray->nSize;
    for (Entry_14066F890* p = pArray->pData; p != pEnd; ++p)
        FreeInner_14066F890(&p->tArray);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}

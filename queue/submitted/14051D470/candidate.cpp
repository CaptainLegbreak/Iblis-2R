struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_14051D470
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Entry_14051D470
{
    char aUnknown00[0x08];
    Inner_14051D470 tArray;     // 0x08
    char aUnknown20[0x20];
};

struct Array_14051D470
{
    Entry_14051D470* pData;     // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

inline void FreeInner_14051D470(Inner_14051D470* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// Frees each entry's inner array, then the outer array's storage when it owns it.
// 0x000000014051D470
void sub_000000014051D470(Array_14051D470* pArray)
{
    Entry_14051D470* pEnd = pArray->pData + pArray->nSize;
    for (Entry_14051D470* p = pArray->pData; p != pEnd; ++p)
        FreeInner_14051D470(&p->tArray);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}

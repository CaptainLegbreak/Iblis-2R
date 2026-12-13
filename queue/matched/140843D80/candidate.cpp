// Releases each element of the pointer array (0x14059BF10), then frees its storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2Inner14059BF10Strc;
void sub_000000014059BF10(D2Inner14059BF10Strc** ppElement);   // 0x000000014059BF10

struct Array_0000000140843D80
{
    D2Inner14059BF10Strc** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140843D80
void sub_0000000140843D80(Array_0000000140843D80* pArray)
{
    for (D2Inner14059BF10Strc** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_000000014059BF10(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

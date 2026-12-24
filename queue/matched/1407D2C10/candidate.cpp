// Releases each element of the pointer array (0x14052D5E0), then frees its storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2Inner14052D5E0Strc;
void sub_000000014052D5E0(D2Inner14052D5E0Strc** ppElement);   // 0x000000014052D5E0

struct Array_00000001407D2C10
{
    D2Inner14052D5E0Strc** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x00000001407D2C10
void sub_00000001407D2C10(Array_00000001407D2C10* pArray)
{
    for (D2Inner14052D5E0Strc** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_000000014052D5E0(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

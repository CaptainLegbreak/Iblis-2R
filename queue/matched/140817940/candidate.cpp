// Drops the reference held by each element (0x14011F490), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_14011F490;
void sub_000000014011F490(Shared_14011F490** ppElement);   // 0x000000014011F490

struct Array_0000000140817940
{
    Shared_14011F490** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140817940
void sub_0000000140817940(Array_0000000140817940* pArray)
{
    for (Shared_14011F490** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_000000014011F490(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

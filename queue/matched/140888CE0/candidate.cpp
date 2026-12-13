// Drops the reference held by each element (0x140144890), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_140144890;
void sub_0000000140144890(Shared_140144890** ppElement);   // 0x0000000140144890

struct Array_0000000140888CE0
{
    Shared_140144890** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140888CE0
void sub_0000000140888CE0(Array_0000000140888CE0* pArray)
{
    for (Shared_140144890** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_0000000140144890(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_14086E1E0
{
    char aData[0x1928];
};

void sub_000000014086E1E0(Object_14086E1E0* pObject);   // 0x000000014086E1E0

struct Array_140876260
{
    Object_14086E1E0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140876260
void sub_0000000140876260(Array_140876260* pArray)
{
    Object_14086E1E0* pEnd = pArray->pData + pArray->nCount;
    for (Object_14086E1E0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_000000014086E1E0(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

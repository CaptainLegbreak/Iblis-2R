struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1404D99C0
{
    char aData[0xE8];
};

Object_1404D99C0* sub_00000001404D99C0(Object_1404D99C0* pThis);   // 0x00000001404D99C0

struct Array_1404D70A0
{
    Object_1404D99C0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001404D70A0
void sub_00000001404D70A0(Array_1404D70A0* pArray)
{
    Object_1404D99C0* pEnd = pArray->pData + pArray->nCount;
    for (Object_1404D99C0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001404D99C0(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_0000000140B90480
{
    char pad00[0xE8];
};
void sub_0000000140B90480(Object_0000000140B90480* pElement);   // 0x0000000140B90480

struct Array_140B8FA60
{
    Object_0000000140B90480* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// 0x0000000140B8FA60
void sub_0000000140B8FA60(Array_140B8FA60* pArray)
{
    Object_0000000140B90480* pEnd = pArray->pData + pArray->nCount;
    for (Object_0000000140B90480* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140B90480(pElement);
    if (pArray->nCapacity >= 0)
    {
        Object_0000000140B90480* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

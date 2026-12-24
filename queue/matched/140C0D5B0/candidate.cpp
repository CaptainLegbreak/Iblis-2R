// 0x0000000140C0D5B0  destroys a dynamic array of 0x50-byte elements: each element's destructor in order, then the
// storage goes back to the default allocator unless the capacity's sign bit marks it as not owned.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C0D5B0
{
    char aData[0x50];
};
struct Message_1406C6E70;
void sub_00000001406C6E70(Message_1406C6E70* pMessage);   // 0x00000001406C6E70

struct Array_140C0D5B0
{
    Element_140C0D5B0* pData;   // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

// 0x0000000140C0D5B0
void sub_0000000140C0D5B0(Array_140C0D5B0* pArray)
{
    for (Element_140C0D5B0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pElement != pEnd; ++pElement)
        sub_00000001406C6E70((Message_1406C6E70*)pElement);
    if (pArray->nCapacity >= 0)
    {
        Element_140C0D5B0* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

// 0x0000000140C0EAD0  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C0EAD0 { unsigned char aData[0x68]; };
struct Message_140CE5E20;
void sub_0000000140CE5E20(Message_140CE5E20* pMessage);   // 0x0000000140CE5E20

struct Array_140C0EAD0
{
    Element_140C0EAD0* pData;   // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10, negative while the storage is not owned
};

// 0x0000000140C0EAD0
void sub_0000000140C0EAD0(Array_140C0EAD0* pArray)
{
    Element_140C0EAD0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C0EAD0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140CE5E20((Message_140CE5E20*)pElement);
    if (pArray->nCapacity >= 0)
    {
        Element_140C0EAD0* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

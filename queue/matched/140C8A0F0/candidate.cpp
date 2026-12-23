// 0x0000000140C8A0F0  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C8A0F0 { unsigned char aData[0x70]; };
struct Message_1407302E0;
void sub_00000001407302E0(Message_1407302E0* pMessage);   // 0x00000001407302E0

struct Array_140C8A0F0
{
    Element_140C8A0F0* pData;   // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10, negative while the storage is not owned
};

// 0x0000000140C8A0F0
void sub_0000000140C8A0F0(Array_140C8A0F0* pArray)
{
    Element_140C8A0F0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C8A0F0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001407302E0((Message_1407302E0*)pElement);
    if (pArray->nCapacity >= 0)
    {
        Element_140C8A0F0* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

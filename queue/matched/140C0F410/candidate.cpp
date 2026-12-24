// Destroys each 0x68-byte element (0x1406BA510), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_0000000140C0F410
{
    unsigned char aData[0x68];
};
struct Message_1406BA510;
void sub_00000001406BA510(Message_1406BA510* pMessage);   // 0x00000001406BA510

struct Array_0000000140C0F410
{
    Element_0000000140C0F410* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140C0F410
void sub_0000000140C0F410(Array_0000000140C0F410* pArray)
{
    for (Element_0000000140C0F410* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_00000001406BA510((Message_1406BA510*)p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

// Destroys each 0x68-byte element (0x1406BE050), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_0000000140C0F970
{
    unsigned char aData[0x68];
};
struct Message_1406BE050;
void sub_00000001406BE050(Message_1406BE050* pMessage);   // 0x00000001406BE050

struct Array_0000000140C0F970
{
    Element_0000000140C0F970* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140C0F970
void sub_0000000140C0F970(Array_0000000140C0F970* pArray)
{
    for (Element_0000000140C0F970* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_00000001406BE050((Message_1406BE050*)p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

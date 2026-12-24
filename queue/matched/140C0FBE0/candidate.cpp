// Destroys each 0x68-byte element (0x1406B6B10), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_0000000140C0FBE0
{
    unsigned char aData[0x68];
};
struct Message_1406B6B10;
void sub_00000001406B6B10(Message_1406B6B10* pMessage);   // 0x00000001406B6B10

struct Array_0000000140C0FBE0
{
    Element_0000000140C0FBE0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140C0FBE0
void sub_0000000140C0FBE0(Array_0000000140C0FBE0* pArray)
{
    for (Element_0000000140C0FBE0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_00000001406B6B10((Message_1406B6B10*)p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

// Destroys each 0x68-byte element (0x14072DD50), then frees the storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_0000000140C8B2A0
{
    unsigned char aData[0x68];
};
struct Message_14072DD50;
void sub_000000014072DD50(Message_14072DD50* pMessage);   // 0x000000014072DD50

struct Array_0000000140C8B2A0
{
    Element_0000000140C8B2A0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140C8B2A0
void sub_0000000140C8B2A0(Array_0000000140C8B2A0* pArray)
{
    for (Element_0000000140C8B2A0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_000000014072DD50((Message_14072DD50*)p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

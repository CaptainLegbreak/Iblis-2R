struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_141313C50
{
    ~Owner_141313C50();   // 0x0000000141313C50
    char aData[0x68];
};


struct Array_14138DF20
{
    Owner_141313C50* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

// Destroys every element of the array, then frees its buffer when the array owns it.
// 0x000000014138DF20
void sub_000000014138DF20(Array_14138DF20* pArray)
{
    Owner_141313C50* pEnd = pArray->pData + pArray->nSize;
    for (Owner_141313C50* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        pElement->~Owner_141313C50();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

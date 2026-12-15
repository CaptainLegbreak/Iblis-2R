struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140C71C50
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C71C50()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


// A 0x80-byte element.
struct Element_140C71C50
{
    Buffer_140C71C50 tFirst;   // 0x0
    char aPad18[0x10];
    Buffer_140C71C50 tSecond;   // 0x28
    char aPad40[0x40];
};

// The array's storage, count and capacity.
struct Array_140C71C50
{
    Element_140C71C50* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element, then frees the storage and forgets it.
// 0x0000000140C71C50
void sub_0000000140C71C50(Array_140C71C50* pArray)
{
    for (Element_140C71C50* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_140C71C50();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

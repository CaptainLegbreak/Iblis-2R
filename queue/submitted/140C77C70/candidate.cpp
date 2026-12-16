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
struct Buffer_140C77C70
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C77C70()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


// A 0x68-byte element.
struct Element_140C77C70
{
    char aPad00[0x8];
    Buffer_140C77C70 tFirst;   // 0x8
    char aPad20[0x18];
    Buffer_140C77C70 tSecond;   // 0x38
    char aPad50[0x18];
};

// The array's storage, count and capacity.
struct Array_140C77C70
{
    Element_140C77C70* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element, then frees the storage and forgets it.
// 0x0000000140C77C70
void sub_0000000140C77C70(Array_140C77C70* pArray)
{
    for (Element_140C77C70* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_140C77C70();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

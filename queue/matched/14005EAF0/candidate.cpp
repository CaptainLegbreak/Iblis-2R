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
struct Buffer_14005EAF0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14005EAF0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};


// A 0x50-byte element.
struct Element_14005EAF0
{
    Buffer_14005EAF0 tFirst;   // 0x0
    char aPad18[0x10];
    Buffer_14005EAF0 tSecond;   // 0x28
    char aPad40[0x10];
};

// The array's storage, count and capacity.
struct Array_14005EAF0
{
    Element_14005EAF0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element, then frees the storage and forgets it.
// 0x000000014005EAF0
void sub_000000014005EAF0(Array_14005EAF0* pArray)
{
    for (Element_14005EAF0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_14005EAF0();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

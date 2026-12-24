struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140BF6800
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140BF6800()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};


// A 0x80-byte element.
struct Element_140BF6800
{
    Buffer_140BF6800 tFirst;   // 0x0
    char aPad18[0x10];
    Buffer_140BF6800 tSecond;   // 0x28
    char aPad40[0x40];
};

// The array's storage, count and capacity.
struct Array_140BF6800
{
    Element_140BF6800* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element, then frees the storage and forgets it.
// 0x0000000140BF6800
void sub_0000000140BF6800(Array_140BF6800* pArray)
{
    for (Element_140BF6800* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_140BF6800();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

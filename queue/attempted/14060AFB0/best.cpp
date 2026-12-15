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
struct Buffer_14060AFB0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14060AFB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A 0x58-byte element that owns a buffer.
struct Element_14060AFB0
{
    Buffer_14060AFB0 tBuffer;   // 0x00
    char aPad18[0x40];
};

struct Array_14060AFB0
{
    Element_14060AFB0* pData;  // 0x00
    long long nSize;           // 0x08
};

// Destroys every element and empties the array (an erase from the first element to the end).
// 0x000000014060AFB0
void sub_000000014060AFB0(Array_14060AFB0* pArray)
{
    if (pArray->nSize)
    {
        Element_14060AFB0* pFirst = pArray->pData;
        for (Element_14060AFB0* pElement = pFirst, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
        {
            pElement->~Element_14060AFB0();
        }
        pArray->nSize = pFirst - pArray->pData;
    }
}

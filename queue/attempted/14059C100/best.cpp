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
struct Buffer_14059C100
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14059C100()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A 0x58-byte element that owns a buffer.
struct Element_14059C100
{
    Buffer_14059C100 tBuffer;   // 0x00
    char aPad18[0x40];
};

struct Array_14059C100
{
    Element_14059C100* pData;  // 0x00
    long long nSize;           // 0x08
};

// Destroys every element and empties the array (an erase from the first element to the end).
// 0x000000014059C100
void sub_000000014059C100(Array_14059C100* pArray)
{
    if (pArray->nSize)
    {
        Element_14059C100* pFirst = pArray->pData;
        for (Element_14059C100* pElement = pFirst, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
        {
            pElement->~Element_14059C100();
        }
        pArray->nSize = pFirst - pArray->pData;
    }
}

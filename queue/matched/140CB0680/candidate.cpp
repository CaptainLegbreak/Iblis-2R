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
struct Buffer_140CB0680
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140CB0680()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A 128-byte element that owns two buffers.
struct Element_140CB0680
{
    Buffer_140CB0680 tFirst;    // 0x00
    char aPad18[0x10];
    Buffer_140CB0680 tSecond;   // 0x28
    char aPad40[0x40];
};

struct Array_140CB0680
{
    Element_140CB0680* pData;  // 0x00
    long long nSize;           // 0x08
};

// Destroys every element, then empties the array.
// 0x0000000140CB0680
void sub_0000000140CB0680(Array_140CB0680* pArray)
{
    for (Element_140CB0680* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_140CB0680();
    }
    pArray->nSize = 0;
}

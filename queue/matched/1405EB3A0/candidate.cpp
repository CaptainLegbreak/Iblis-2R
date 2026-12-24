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
struct Buffer_1405EB3A0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405EB3A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A 0x438-byte element: a buffer, inline storage, and a flag for whether it holds a value.
struct Element_1405EB3A0
{
    unsigned long long nKey;     // 0x00
    Buffer_1405EB3A0 tBuffer;    // 0x08
    char aInline[0x414];         // 0x20
    bool bValid;                 // 0x434

    ~Element_1405EB3A0()
    {
        bValid = false;
    }
};

struct Array_1405EB3A0
{
    Element_1405EB3A0* pData;  // 0x00
    long long nSize;           // 0x08
};

// Destroys every element, then empties the array.
// 0x00000001405EB3A0
void sub_00000001405EB3A0(Array_1405EB3A0* pArray)
{
    for (Element_1405EB3A0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_1405EB3A0();
    }
    pArray->nSize = 0;
}

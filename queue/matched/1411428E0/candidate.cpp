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
struct Buffer_1411428E0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1411428E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// An 80-byte element that owns two buffers.
struct Element_1411428E0
{
    Buffer_1411428E0 tFirst;    // 0x00
    char aPad18[0x10];
    Buffer_1411428E0 tSecond;   // 0x28
    char aPad40[0x10];
};

struct Array_1411428E0
{
    Element_1411428E0* pData;  // 0x00
    long long nSize;           // 0x08
};

// Destroys every element, then empties the array.
// 0x00000001411428E0
void sub_00000001411428E0(Array_1411428E0* pArray)
{
    for (Element_1411428E0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        pElement->~Element_1411428E0();
    }
    pArray->nSize = 0;
}

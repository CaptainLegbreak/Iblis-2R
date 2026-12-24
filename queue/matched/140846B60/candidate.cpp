struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140846B60
{
    char aData[0x4C];
};

struct Allocator_140846B60
{
    void deallocate(Element_140846B60* pMemory, unsigned long long nCount)
    {
        sub_000000014066C7B0()->Free(pMemory);
    }
};

struct Vector_140846B60
{
    Element_140846B60* pBegin;                // 0x00
    Element_140846B60* pEnd;                  // 0x08
    Element_140846B60* pCapacity;             // 0x10

    void ChangeArray(Element_140846B60* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x4C-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x0000000140846B60
void Vector_140846B60::ChangeArray(Element_140846B60* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140846B60*& pFirst = pBegin;
    Element_140846B60*& pLast = pEnd;
    Element_140846B60*& pLimit = pCapacity;
    if (pFirst)
        Allocator_140846B60().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

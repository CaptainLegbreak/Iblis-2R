struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140686760
{
    char aData[0x2C];
};

struct Allocator_140686760
{
    void deallocate(Element_140686760* pMemory, unsigned long long nCount)
    {
        sub_000000014066C7B0()->Free(pMemory);
    }
};

struct Vector_140686760
{
    Element_140686760* pBegin;                // 0x00
    Element_140686760* pEnd;                  // 0x08
    Element_140686760* pCapacity;             // 0x10

    void ChangeArray(Element_140686760* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x2C-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x0000000140686760
void Vector_140686760::ChangeArray(Element_140686760* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140686760*& pFirst = pBegin;
    Element_140686760*& pLast = pEnd;
    Element_140686760*& pLimit = pCapacity;
    if (pFirst)
        Allocator_140686760().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

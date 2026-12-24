struct IAllocator_140846BE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140846BE0* sub_000000014066C7B0();   // 0x000000014066C7B0
// iblis: differs the allocator type is named for this unit; layout and call are the same

struct Element_140846BE0
{
    char aData[0x38];
};

struct Allocator_140846BE0
{
    void deallocate(Element_140846BE0* pMemory, unsigned long long nCount)
    {
        sub_000000014066C7B0()->Free(pMemory);
    }
};

struct Vector_140846BE0
{
    Element_140846BE0* pBegin;                // 0x00
    Element_140846BE0* pEnd;                  // 0x08
    Element_140846BE0* pCapacity;             // 0x10

    void ChangeArray(Element_140846BE0* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x4C-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x0000000140846BE0
void Vector_140846BE0::ChangeArray(Element_140846BE0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_140846BE0*& pFirst = pBegin;
    Element_140846BE0*& pLast = pEnd;
    Element_140846BE0*& pLimit = pCapacity;
    if (pFirst)
        Allocator_140846BE0().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B79D0
{
    char aData[0x2C];
};

struct Allocator_1408B79D0
{
    void deallocate(Element_1408B79D0* pMemory, unsigned long long nCount)
    {
        sub_00000001406DC3E0()->Free(pMemory);
    }
};

struct Vector_1408B79D0
{
    Element_1408B79D0* pBegin;                // 0x00
    Element_1408B79D0* pEnd;                  // 0x08
    Element_1408B79D0* pCapacity;             // 0x10

    void ChangeArray(Element_1408B79D0* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x2C-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x00000001408B79D0
void Vector_1408B79D0::ChangeArray(Element_1408B79D0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1408B79D0*& pFirst = pBegin;
    Element_1408B79D0*& pLast = pEnd;
    Element_1408B79D0*& pLimit = pCapacity;
    if (pFirst)
        Allocator_1408B79D0().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

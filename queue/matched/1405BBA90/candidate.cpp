struct IAllocator_1405BBA90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1405BBA90* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs the allocator type is named for this unit; layout and call are the same

struct Element_1405BBA90
{
    char aData[0xD0];
};

struct Allocator_1405BBA90
{
    void deallocate(Element_1405BBA90* pMemory, unsigned long long nCount)
    {
        sub_00000001406DC3E0()->Free(pMemory);
    }
};

struct Vector_1405BBA90
{
    Element_1405BBA90* pBegin;                // 0x00
    Element_1405BBA90* pEnd;                  // 0x08
    Element_1405BBA90* pCapacity;             // 0x10

    void ChangeArray(Element_1405BBA90* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 0x4C-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x00000001405BBA90
void Vector_1405BBA90::ChangeArray(Element_1405BBA90* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1405BBA90*& pFirst = pBegin;
    Element_1405BBA90*& pLast = pEnd;
    Element_1405BBA90*& pLimit = pCapacity;
    if (pFirst)
        Allocator_1405BBA90().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

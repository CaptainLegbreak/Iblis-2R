struct IAllocator_14053E030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053E030* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs the allocator type is named for this unit; layout and call are the same

struct Element_14053E030
{
    char aData[0x4];
};

struct Allocator_14053E030
{
    void deallocate(Element_14053E030* pMemory, unsigned long long nCount)
    {
        sub_00000001406DC3E0()->Free(pMemory);
    }
};

struct Vector_14053E030
{
    Element_14053E030* pBegin;                // 0x00
    Element_14053E030* pEnd;                  // 0x08
    Element_14053E030* pCapacity;             // 0x10

    void ChangeArray(Element_14053E030* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 4-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x000000014053E030
void Vector_14053E030::ChangeArray(Element_14053E030* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_14053E030*& pFirst = pBegin;
    Element_14053E030*& pLast = pEnd;
    Element_14053E030*& pLimit = pCapacity;
    if (pFirst)
        Allocator_14053E030().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

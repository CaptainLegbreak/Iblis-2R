struct IAllocator_1406F6320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1406F6320* sub_00000001406DC3E0();   // 0x00000001406DC3E0
// iblis: differs the allocator type is named for this unit; layout and call are the same

struct Element_1406F6320
{
    char aData[0x8];
};

struct Allocator_1406F6320
{
    void deallocate(Element_1406F6320* pMemory, unsigned long long nCount)
    {
        sub_00000001406DC3E0()->Free(pMemory);
    }
};

struct Vector_1406F6320
{
    Element_1406F6320* pBegin;                // 0x00
    Element_1406F6320* pEnd;                  // 0x08
    Element_1406F6320* pCapacity;             // 0x10

    void ChangeArray(Element_1406F6320* pNew, unsigned long long nSize, unsigned long long nCapacity);
};

// Replaces a vector's storage of 8-byte elements: frees the old block and takes the new one with its size and
// capacity (the standard vector's _Change_array, with trivially destructible elements).
// 0x00000001406F6320
void Vector_1406F6320::ChangeArray(Element_1406F6320* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Element_1406F6320*& pFirst = pBegin;
    Element_1406F6320*& pLast = pEnd;
    Element_1406F6320*& pLimit = pCapacity;
    if (pFirst)
        Allocator_1406F6320().deallocate(pFirst, static_cast<unsigned long long>(pLimit - pFirst));
    pFirst = pNew;
    pLast = pNew + nSize;
    pLimit = pNew + nCapacity;
}

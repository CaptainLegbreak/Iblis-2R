// 0x00000001410F96A0  lane 2r-djd1
// Destroys an array of 0x38-byte polymorphic elements: runs each element's virtual destructor, then gives the storage
// back to the allocator unless the array does not own it (the top bit of the capacity word).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1410F96A0
{
    virtual ~Element_1410F96A0();
    char pad08[0x38 - 0x8];
};

struct Array_1410F96A0
{
    Element_1410F96A0* pData;                         // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001410F96A0
void sub_00000001410F96A0(Array_1410F96A0* pArray)
{
    Element_1410F96A0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1410F96A0* p = pArray->pData; p != pEnd; ++p)
        p->~Element_1410F96A0();
    if (!pArray->bNotOwned)
    {
        Element_1410F96A0* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

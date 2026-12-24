// 0x0000000141075300  lane 2r-djd1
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141075300
{
    virtual ~Element_141075300();
    char pad08[0x38 - 0x8];
};

struct Array_141075300
{
    Element_141075300* pData;                         // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000141075300
void sub_0000000141075300(Array_141075300* pArray)
{
    Element_141075300* pEnd = pArray->pData + pArray->nCount;
    for (Element_141075300* p = pArray->pData; p != pEnd; ++p)
        p->~Element_141075300();
    if (!pArray->bNotOwned)
    {
        Element_141075300* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

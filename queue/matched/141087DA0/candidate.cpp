struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 0x50-byte polymorphic element.
struct Element_141087DA0
{
    virtual ~Element_141087DA0();
    char aData[0x48];
};

struct Array_141087DA0
{
    Element_141087DA0* pData;           // 0x00
    long long nCount;                   // 0x08
    long long nCapacity;                // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000141087DA0
void sub_0000000141087DA0(Array_141087DA0* pArray)
{
    Element_141087DA0* p = pArray->pData;
    Element_141087DA0* pEnd = p + pArray->nCount;
    for (; p != pEnd; ++p)
        p->~Element_141087DA0();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}

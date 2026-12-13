struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 0x20-byte polymorphic element with a virtual destructor.
struct Element_141123190
{
    virtual ~Element_141123190();
    char _unk0x08[0x18];                    // 0x08
};

struct Array_141123190
{
    Element_141123190* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every element in place, then frees the storage when the array owns it.
// 0x0000000141123190
void sub_0000000141123190(Array_141123190* pArray)
{
    Element_141123190* pElement = pArray->pData;
    Element_141123190* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        pElement->~Element_141123190();

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 0x20-byte polymorphic element with a virtual destructor.
struct Element_14109EA60
{
    virtual ~Element_14109EA60();
    char _unk0x08[0x18];                    // 0x08
};

struct Array_14109EA60
{
    Element_14109EA60* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every element in place, then frees the storage when the array owns it.
// 0x000000014109EA60
void sub_000000014109EA60(Array_14109EA60* pArray)
{
    Element_14109EA60* pElement = pArray->pData;
    Element_14109EA60* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        pElement->~Element_14109EA60();

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

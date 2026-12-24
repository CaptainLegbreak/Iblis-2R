struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140483EF0;
void sub_0000000140483EF0(Object_140483EF0* pThis);   // 0x0000000140483EF0

// A 0x1F8-byte element: an owned block (owned while the capacity is not negative) and an object at +0x50.
struct Element_140B8F8A0
{
    void* pData;                // 0x00
    unsigned long long nCount;  // 0x08
    long long nCapacity;        // 0x10
    char pad18[0x50 - 0x18];
    char aObject[0x1D8 - 0x50]; // 0x50
};

// An array of those elements whose block is owned while the capacity is not negative.
struct Array_140B8F8A0
{
    Element_140B8F8A0* pData;   // 0x00
    unsigned long long nCount;  // 0x08
    long long nCapacity;        // 0x10
};

// Destroys every element (its object, then its owned block), then frees the owned array block.
// 0x0000000140B8F8A0
void sub_0000000140B8F8A0(Array_140B8F8A0* pArray)
{
    Element_140B8F8A0* pElement = pArray->pData;
    Element_140B8F8A0* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
    {
        sub_0000000140483EF0(reinterpret_cast<Object_140483EF0*>(pElement->aObject));
        if (pElement->nCapacity >= 0)
        {
            void* pData = pElement->pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = 0;
    }
}

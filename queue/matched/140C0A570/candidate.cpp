struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_14008D240;
void sub_000000014008D240(Object_14008D240* pThis);   // 0x000000014008D240

// A 0x1F8-byte element: an owned block (owned while the capacity is not negative) and an object at +0x50.
struct Element_140C0A570
{
    void* pData;                // 0x00
    unsigned long long nCount;  // 0x08
    long long nCapacity;        // 0x10
    char pad18[0x50 - 0x18];
    char aObject[0x1F8 - 0x50]; // 0x50
};

// An array of those elements whose block is owned while the capacity is not negative.
struct Array_140C0A570
{
    Element_140C0A570* pData;   // 0x00
    unsigned long long nCount;  // 0x08
    long long nCapacity;        // 0x10
};

// Destroys every element (its object, then its owned block), then frees the owned array block.
// 0x0000000140C0A570
void sub_0000000140C0A570(Array_140C0A570* pArray)
{
    Element_140C0A570* pElement = pArray->pData;
    Element_140C0A570* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
    {
        sub_000000014008D240(reinterpret_cast<Object_14008D240*>(pElement->aObject));
        if (pElement->nCapacity >= 0)
        {
            void* pData = pElement->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140BDC5E0
{
    virtual ~Element_140BDC5E0();
    char aData[0x50];
};

struct Array_140BDC5E0
{
    Element_140BDC5E0* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys every element, then frees owned storage.
// 0x0000000140BDC5E0
void sub_0000000140BDC5E0(Array_140BDC5E0* pArray)
{
    Element_140BDC5E0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140BDC5E0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->~Element_140BDC5E0();
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

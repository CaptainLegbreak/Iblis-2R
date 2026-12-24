struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1404C1DC0;
void sub_00000001404C1DC0(Object_1404C1DC0* pObject);   // 0x00000001404C1DC0

struct Element_1404D7110
{
    void* p00;          // 0x00
    char aData[0x2A8];   // 0x08
};

struct Array_1404D7110
{
    Element_1404D7110* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's body (at +8), then frees the storage when the array owns it.
// 0x00000001404D7110
void sub_00000001404D7110(Array_1404D7110* pArray)
{
    Element_1404D7110* pEnd = pArray->pData + pArray->nCount;
    for (Element_1404D7110* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001404C1DC0((Object_1404C1DC0*)pElement->aData);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

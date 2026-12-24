struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1404BBA90;
void sub_00000001404BBA90(Owner_1404BBA90* pOwner);   // 0x00000001404BBA90

struct Element_1404D7180
{
    void* p00;          // 0x00
    char aData[0x40];   // 0x08
};

struct Array_1404D7180
{
    Element_1404D7180* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's body (at +8), then frees the storage when the array owns it.
// 0x00000001404D7180
void sub_00000001404D7180(Array_1404D7180* pArray)
{
    Element_1404D7180* pEnd = pArray->pData + pArray->nCount;
    for (Element_1404D7180* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001404BBA90((Owner_1404BBA90*)pElement->aData);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

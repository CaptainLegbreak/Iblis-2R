struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1408D6E70
{
    unsigned long long nKey;
    unsigned char aValue[0x68];
};
struct Object_1408D77E0;
void sub_00000001408D77E0(Object_1408D77E0* pObject);   // 0x00000001408D77E0

struct Array_1408D6E70
{
    Element_1408D6E70* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's value, then frees the storage when the array owns it.
// 0x00000001408D6E70
void sub_00000001408D6E70(Array_1408D6E70* pArray)
{
    Element_1408D6E70* pEnd = pArray->pData + pArray->nCount;
    for (Element_1408D6E70* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001408D77E0((Object_1408D77E0*)pElement->aValue);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

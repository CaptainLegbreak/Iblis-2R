struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140865970
{
    unsigned long long nKey;
    unsigned char aValue[0x68];
};
struct Object_1408662E0;
void sub_00000001408662E0(Object_1408662E0* pObject);   // 0x00000001408662E0

struct Array_140865970
{
    Element_140865970* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's value, then frees the storage when the array owns it.
// 0x0000000140865970
void sub_0000000140865970(Array_140865970* pArray)
{
    Element_140865970* pEnd = pArray->pData + pArray->nCount;
    for (Element_140865970* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001408662E0((Object_1408662E0*)pElement->aValue);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

// 0x00000001407670E0  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1407670E0 { void* pValue; };
struct Owner_140766D00;
void sub_0000000140766D00(Owner_140766D00* pOwner);   // 0x0000000140766D00

struct Array_1407670E0
{
    Element_1407670E0* pData;   // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10, negative while the storage is not owned
};

// 0x00000001407670E0
void sub_00000001407670E0(Array_1407670E0* pArray)
{
    Element_1407670E0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1407670E0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140766D00((Owner_140766D00*)pElement);
    if (pArray->nCapacity >= 0)
    {
        Element_1407670E0* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

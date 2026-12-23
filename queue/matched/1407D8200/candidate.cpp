// 0x00000001407D8200  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1407D8200 { void* pValue; };
struct Owner_1407D7E20;
void sub_00000001407D7E20(Owner_1407D7E20* pOwner);   // 0x00000001407D7E20

struct Array_1407D8200
{
    Element_1407D8200* pData;   // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10, negative while the storage is not owned
};

// 0x00000001407D8200
void sub_00000001407D8200(Array_1407D8200* pArray)
{
    Element_1407D8200* pEnd = pArray->pData + pArray->nCount;
    for (Element_1407D8200* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001407D7E20((Owner_1407D7E20*)pElement);
    if (pArray->nCapacity >= 0)
    {
        Element_1407D8200* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_1410F4430
{
    char aData[0x28];
};
void sub_00000001410EEA20(Element_1410F4430* pElement);   // 0x00000001410EEA20
struct Array_1410F4430
{
    Element_1410F4430* pData;          // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10  negative: storage not owned
};
// Destroys every element of the array, then frees its storage unless it is borrowed.
// 0x00000001410F4430
void sub_00000001410F4430(Array_1410F4430* pArray)
{
    Element_1410F4430* pEnd = pArray->pData + pArray->nCount;
    for (Element_1410F4430* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001410EEA20(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

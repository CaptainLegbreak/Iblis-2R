// Destroys each 0x78-byte element (0x1400872C0), then frees the array's storage when owned and clears the data pointer.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_0000000140086CC0
{
    unsigned char aData[0x78];
};
void sub_00000001400872C0(Element_0000000140086CC0* pElement);   // 0x00000001400872C0

struct Array_0000000140086CC0
{
    Element_0000000140086CC0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// 0x0000000140086CC0
void sub_0000000140086CC0(Array_0000000140086CC0* pArray)
{
    for (Element_0000000140086CC0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        sub_00000001400872C0(p);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

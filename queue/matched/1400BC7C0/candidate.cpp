struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1400BC7C0
{
    void* aData[2];
};

void sub_0000000140663DD0(Element_1400BC7C0* pElement);   // 0x0000000140663DD0
// iblis: differs only the element is passed here; the other units declare three more arguments this call leaves unset

struct Array_1400BC7C0
{
    Element_1400BC7C0* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys every element, then frees owned storage.
// 0x00000001400BC7C0
void sub_00000001400BC7C0(Array_1400BC7C0* pArray)
{
    Element_1400BC7C0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1400BC7C0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140663DD0(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1400A5850
{
    void* aData[2];
};

void sub_00000001405F4490(Element_1400A5850* pElement);   // 0x00000001405F4490
// iblis: differs only the element is passed here; the other units declare three more arguments this call leaves unset

struct Array_1400A5850
{
    Element_1400A5850* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys every element, then frees owned storage.
// 0x00000001400A5850
void sub_00000001400A5850(Array_1400A5850* pArray)
{
    Element_1400A5850* pEnd = pArray->pData + pArray->nCount;
    for (Element_1400A5850* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001405F4490(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140530660;
void sub_0000000140530660(Object_140530660* pObject);   // 0x0000000140530660

struct Element_140545960
{
    void* p00;          // 0x00
    char aData[0x2A8];   // 0x08
};

struct Array_140545960
{
    Element_140545960* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's body (at +8), then frees the storage when the array owns it.
// 0x0000000140545960
void sub_0000000140545960(Array_140545960* pArray)
{
    Element_140545960* pEnd = pArray->pData + pArray->nCount;
    for (Element_140545960* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140530660((Object_140530660*)pElement->aData);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

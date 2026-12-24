struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An array whose memory comes from the default allocator; a negative capacity means the memory is not owned.
struct Element_140685E70
{
    void* pData;                // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

struct Element_1406863A0
{
    Element_140685E70 tName;           // 0x00
    char aRest[0xD0 - 0x18];
};

// The array's storage release, inlined.
__forceinline void Array_Free_1406863A0(Element_140685E70* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

// Destroys every element (each frees its leading array), then frees the storage and clears the pointer.
// 0x00000001406863A0
void sub_00000001406863A0(Element_140685E70* pArray)
{
    Element_1406863A0* pElement = (Element_1406863A0*)pArray->pData;
    Element_1406863A0* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        Array_Free_1406863A0(&pElement->tName);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

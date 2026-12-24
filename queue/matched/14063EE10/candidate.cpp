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
struct Array_14063EE10
{
    void* pData;                // 0x00
    long long nCount;           // 0x08
    long long nCapacity;        // 0x10
};

struct Element_14063EE10
{
    Array_14063EE10 tName;           // 0x00
    char aRest[0x128 - 0x18];
};

// The array's storage release, inlined.
__forceinline void Array_Free_14063EE10(Array_14063EE10* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

// Destroys every element (each frees its leading array), then frees the storage and clears the pointer.
// 0x000000014063EE10
void sub_000000014063EE10(Array_14063EE10* pArray)
{
    Element_14063EE10* pElement = (Element_14063EE10*)pArray->pData;
    Element_14063EE10* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        Array_Free_14063EE10(&pElement->tName);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}

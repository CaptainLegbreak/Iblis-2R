struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An optional 0x220-byte value.
struct Optional_140C0AD50
{
    unsigned long long aValue[0x220 / 8];   // 0x000
    bool bHasValue;                         // 0x220
};

void sub_0000000140C0B450(Optional_140C0AD50* pValue);   // 0x0000000140C0B450

// A growable array; a negative capacity means the storage is not owned.
struct Array_140C0AD50
{
    Optional_140C0AD50* pData;              // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every element that holds a value, then frees the storage when the array owns it.
// 0x0000000140C0AD50
void sub_0000000140C0AD50(Array_140C0AD50* pArray)
{
    Optional_140C0AD50* pEnd = pArray->pData + pArray->nCount;
    for (Optional_140C0AD50* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        if (pElement->bHasValue)
            sub_0000000140C0B450(pElement);
        pElement->bHasValue = false;
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_140704D10 { 
    void Clear();   // 0x0000000140704D10
char _unk0x00[0xD8]; };

struct Array_140704110
{
    Owner_140704D10* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0xD8-byte element in place, then frees the storage when the array owns it.
// 0x0000000140704110
void sub_0000000140704110(Array_140704110* pArray)
{
    Owner_140704D10* pElement = pArray->pData;
    Owner_140704D10* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        pElement->Clear();

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

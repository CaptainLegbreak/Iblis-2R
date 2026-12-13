struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C86820 { char _unk0x00[0xB0]; };
void sub_0000000140D7B3B0(Element_140C86820* pElement);   // 0x0000000140D7B3B0

struct Array_140C86820
{
    Element_140C86820* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0xB0-byte element in place, then frees the storage when the array owns it.
// 0x0000000140C86820
void sub_0000000140C86820(Array_140C86820* pArray)
{
    Element_140C86820* pElement = pArray->pData;
    Element_140C86820* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_0000000140D7B3B0(pElement);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

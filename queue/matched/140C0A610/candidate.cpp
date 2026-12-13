struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_140C0A610
{
    virtual ~Element_140C0A610();
    char pad08[0x20];
};

struct Array_140C0A610
{
    Element_140C0A610* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of 40-byte polymorphic elements: runs each virtual destructor, then frees the storage when the
// array owns it.
// 0x0000000140C0A610
void sub_0000000140C0A610(Array_140C0A610* pArray)
{
    for (Element_140C0A610* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        p->~Element_140C0A610();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

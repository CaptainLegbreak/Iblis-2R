struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Element_140B8F940
{
    virtual ~Element_140B8F940();
    char pad08[0x20];
};

struct Array_140B8F940
{
    Element_140B8F940* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of 40-byte polymorphic elements: runs each virtual destructor, then frees the storage when the
// array owns it.
// 0x0000000140B8F940
void sub_0000000140B8F940(Array_140B8F940* pArray)
{
    for (Element_140B8F940* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        p->~Element_140B8F940();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

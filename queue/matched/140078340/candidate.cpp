struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Element_140078340
{
    char pad00[0x10];
    char tMember[0x700];           // 0x10
};
struct Object_140078550
{
    ~Object_140078550();   // 0x0000000140078550
};

struct Array_140078340
{
    Element_140078340* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of 0x790-byte elements: destroys the member at +0x10 of each, then frees the storage when the
// array owns it.
// 0x0000000140078340
void sub_0000000140078340(Array_140078340* pArray)
{
    for (Element_140078340* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        ((Object_140078550*)(p->tMember))->~Object_140078550();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

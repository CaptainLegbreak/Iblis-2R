struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Element_140087100
{
    char pad00[0x10];
    char tMember[0x780];           // 0x10
};
struct Object_140087380
{
    ~Object_140087380();   // 0x0000000140087380
};

struct Array_140087100
{
    Element_140087100* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of 0x790-byte elements: destroys the member at +0x10 of each, then frees the storage when the
// array owns it.
// 0x0000000140087100
void sub_0000000140087100(Array_140087100* pArray)
{
    for (Element_140087100* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        ((Object_140087380*)(p->tMember))->~Object_140087380();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Member_1409A5040 { char _unk0x00[0x228]; };
struct Element_1409A4E20
{
    char _unk0x00[0x08];
    Member_1409A5040 tMember;               // 0x08
};
void sub_00000001409A5040(Member_1409A5040* pMember);   // 0x00000001409A5040

struct Array_1409A4E20
{
    Element_1409A4E20* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys the member at +0x08 of every 0x230-byte element, then frees the storage when the array owns it.
struct Member_00000001415BD600;

// 0x00000001409A4E20
void sub_00000001409A4E20(Member_00000001415BD600* pMember)
{
    Array_1409A4E20* pArray = (Array_1409A4E20*)pMember;
    Element_1409A4E20* pElement = pArray->pData;
    Element_1409A4E20* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_00000001409A5040(&pElement->tMember);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

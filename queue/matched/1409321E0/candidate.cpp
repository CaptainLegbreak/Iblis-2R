struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Member_140932400 { char _unk0x00[0x228]; };
struct Element_1409321E0
{
    char _unk0x00[0x08];
    Member_140932400 tMember;               // 0x08
};
void sub_0000000140932400(Member_140932400* pMember);   // 0x0000000140932400

struct Array_1409321E0
{
    Element_1409321E0* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys the member at +0x08 of every 0x230-byte element, then frees the storage when the array owns it.
struct Member_000000014152EE60;

// 0x00000001409321E0
void sub_00000001409321E0(Member_000000014152EE60* pMember)
{
    Array_1409321E0* pArray = (Array_1409321E0*)pMember;
    Element_1409321E0* pElement = pArray->pData;
    Element_1409321E0* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        sub_0000000140932400(&pElement->tMember);

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

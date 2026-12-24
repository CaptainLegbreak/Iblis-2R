struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140510D30
{
    char _unk0x00[0x10];
};

// Array of 0x10-byte elements that owns its storage unless the capacity is negative.
struct Member38_14050F630
{
    Element_140510D30* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
};

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310

// Move assignment: destroys this array's elements, frees its storage, then takes the right-hand array's.
// 0x0000000140510D30
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight)
{
    if (pThis != pRight)
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pThis->pData, (SharedPtr_1404D9940*)(pThis->pData + pThis->nCount));
        if (pThis->nCapacity >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->pData = nullptr;
        }
        sub_0000000140510310(pThis, pRight);
    }
    return pThis;
}

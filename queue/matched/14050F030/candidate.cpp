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

struct Outer_14050F030
{
    Member38_14050F630 tArray;      // 0x00
    char _unk0x18[0x40];
    int n58;                        // 0x58
    unsigned long long q60;         // 0x60
};

// 0x000000014050F030
Outer_14050F030* sub_000000014050F030(Outer_14050F030* pThis, Outer_14050F030* pRight)
{
    if (&pThis->tArray != &pRight->tArray)
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)pThis->tArray.pData, (SharedPtr_1404D9940*)(pThis->tArray.pData + pThis->tArray.nCount));
        if (pThis->tArray.nCapacity >= 0)
        {
            void* pMemory = pThis->tArray.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->tArray.pData = nullptr;
        }
        sub_0000000140510310(&pThis->tArray, &pRight->tArray);
    }
    pThis->n58 = pRight->n58;
    pThis->q60 = pRight->q60;
    return pThis;
}

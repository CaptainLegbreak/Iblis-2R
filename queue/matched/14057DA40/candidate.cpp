struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14057F740
{
    char _unk0x00[0x10];
};

// Array of 0x10-byte elements that owns its storage unless the capacity is negative.
struct Member38_14057E040
{
    Element_14057F740* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
};

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20

struct Outer_14057DA40
{
    Member38_14057E040 tArray;      // 0x00
    char _unk0x18[0x40];
    int n58;                        // 0x58
    unsigned long long q60;         // 0x60
};

// 0x000000014057DA40
Outer_14057DA40* sub_000000014057DA40(Outer_14057DA40* pThis, Outer_14057DA40* pRight)
{
    if (&pThis->tArray != &pRight->tArray)
    {
        sub_0000000140548190((SharedPtr_140548190*)pThis->tArray.pData, (SharedPtr_140548190*)(pThis->tArray.pData + pThis->tArray.nCount));
        if (pThis->tArray.nCapacity >= 0)
        {
            void* pMemory = pThis->tArray.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->tArray.pData = nullptr;
        }
        sub_000000014057ED20(&pThis->tArray, &pRight->tArray);
    }
    pThis->n58 = pRight->n58;
    pThis->q60 = pRight->q60;
    return pThis;
}

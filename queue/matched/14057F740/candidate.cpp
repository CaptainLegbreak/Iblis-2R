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

// Move assignment: destroys this array's elements, frees its storage, then takes the right-hand array's.
// 0x000000014057F740
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight)
{
    if (pThis != pRight)
    {
        sub_0000000140548190((SharedPtr_140548190*)pThis->pData, (SharedPtr_140548190*)(pThis->pData + pThis->nCount));
        if (pThis->nCapacity >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pData = nullptr;
        }
        sub_000000014057ED20(pThis, pRight);
    }
    return pThis;
}

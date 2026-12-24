struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;
};
void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70

struct sub_0000000140BC82C0_Held
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140BC82C0_Obj
{
    void* pData;
    char pad8[8];
    long long nCapacity;
    char pad18[0x10];
    union { sub_0000000140064930_Slot slot; unsigned char nTag; };
};

// 0x0000000140BC82C0
void sub_0000000140BC82C0(sub_0000000140BC82C0_Obj* pThis)
{
    sub_0000000140BC82C0_Held* pHeld;
    if (pThis->nTag & 1)
        pHeld = (sub_0000000140BC82C0_Held*)(pThis->slot.nTagged & ~1ull);
    else
        pHeld = (sub_0000000140BC82C0_Held*)&pThis->slot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pThis->slot);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

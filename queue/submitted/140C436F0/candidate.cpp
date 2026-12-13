struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;
};
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

struct sub_0000000140C436F0_Held
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140C436F0_Obj
{
    void* pData;
    char pad8[8];
    long long nCapacity;
    char pad18[0x10];
    union { sub_0000000140069E80_Slot slot; unsigned char nTag; };
};

// 0x0000000140C436F0
void sub_0000000140C436F0(sub_0000000140C436F0_Obj* pThis)
{
    sub_0000000140C436F0_Held* pHeld;
    if (pThis->nTag & 1)
        pHeld = (sub_0000000140C436F0_Held*)(pThis->slot.nTagged & ~1ull);
    else
        pHeld = (sub_0000000140C436F0_Held*)&pThis->slot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pThis->slot);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

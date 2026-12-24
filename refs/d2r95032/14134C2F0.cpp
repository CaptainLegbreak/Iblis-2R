struct Object_14134C2F0
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_14134C2F0
{
    char pad00[0x10];
    void* pData;                            // 0x10
    char pad18[0x8];
    long long nCapacity;                    // 0x20
    char pad28[0x38 - 0x28];
    sub_0000000140069E80_Slot tSlot;                   // 0x38
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

// 0x000000014134C2F0
void sub_000000014134C2F0(Owner_14134C2F0* pThis)
{
    Object_14134C2F0* pObject;
    if (*(unsigned char*)&pThis->tSlot & 1)
        pObject = (Object_14134C2F0*)(pThis->tSlot.nTagged & ~1ull);
    else
        pObject = (Object_14134C2F0*)&pThis->tSlot;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->tSlot);
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct sub_00000001401AC680_Obj { char pad[0x10]; void* pHandle; char pad2[8]; void* pData; char pad3[8]; long long nCapacity; };
void sub_00000001401AC680(sub_00000001401AC680_Obj* pThis);   // 0x00000001401AC680

// A queued entry (0x138 bytes); its head is the buffer that 0x1401AC680 frees.
struct Entry_1401AB570
{
    sub_00000001401AC680_Obj tHead;
    char a38[0x138 - sizeof(sub_00000001401AC680_Obj)];
};

struct Child_1401AB570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Reset();

    char a08[0x48];
    bool bActive;                           // 0x50
};

struct Object_1401AB570
{
    char a00[0x50];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    char a53[0x05];
    Child_1401AB570** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char a68[0x08];
    int n70;                                // 0x70
    int n74;                                // 0x74
    char a78[0x199 - 0x78];
    bool b199;                              // 0x199
    char a19A[0x1B0 - 0x19A];
    Entry_1401AB570** ppBlocks;             // 0x1B0
    unsigned long long nBlocks;             // 0x1B8
    unsigned long long nFirst;              // 0x1C0
    unsigned long long nCount;              // 0x1C8
};

// Clears the queued entries and resets every active child.
// 0x00000001401AB570
void sub_00000001401AB570(Object_1401AB570* pThis)
{
    pThis->b199 = false;
    pThis->n70 = pThis->b52 ? 0 : pThis->n70;
    pThis->n74 = 0;
    for (unsigned long long* pCount = &pThis->nCount; *pCount; )
    {
        unsigned long long nFirst = pThis->nFirst;
        sub_00000001401AC680(&pThis->ppBlocks[(nFirst >> 3) & (pThis->nBlocks - 1)][nFirst & 7].tHead);
        --pThis->nCount;
        ++pThis->nFirst;
    }
    Child_1401AB570** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_1401AB570** pp = pThis->ppChildren; pp != ppEnd; ++pp)
    {
        Child_1401AB570* pChild = *pp;
        if (pChild->bActive)
            pChild->Reset();
    }
}

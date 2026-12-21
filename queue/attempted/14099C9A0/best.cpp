// 0x000000014099C9A0  assigns a type-erased value held at +0x38: destroys and releases the current one, then asks
// the source for its size and alignment and clones it into the 0x28-byte inline buffer when it fits there, or into
// a block from the process allocator otherwise (the slot then holds the block's address with bit 0 set).

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocateFn_14099C9A0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14099C9A0 { void* pSlot0; AllocateFn_14099C9A0 pfnAllocate; };

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Layout_14099C9A0
{
    unsigned long long nSize;           // 0x00
    unsigned long long nAlignment;      // 0x08
    bool bInline;                       // 0x10
};

struct Value_14099C9A0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Slot1();
    virtual void GetLayout(Layout_14099C9A0* pLayout) const;
    virtual void Slot3();
    virtual void CloneInto(void* pMemory) const;
};

struct Slot_14099C9A0
{
    union
    {
        Tagged14005F1C0 tTag;
        char aBuffer[0x28];
    };

    Value_14099C9A0* Get()
    {
        return tTag.bHeap ? (Value_14099C9A0*)(tTag.nValue & ~1ull) : (Value_14099C9A0*)this;
    }
};

struct Owner_14099C9A0
{
    char aUnk00[0x38];
    Slot_14099C9A0 tSlot;               // 0x38
};

// 0x000000014099C9A0
Owner_14099C9A0* sub_000000014099C9A0(Owner_14099C9A0* pThis, Slot_14099C9A0* pSource)
{
    Slot_14099C9A0* pSlot = &pThis->tSlot;
    if (pSource == pSlot)
        return pThis;
    Value_14099C9A0* pCurrent = pSlot->Get();
    if (pCurrent)
    {
        pCurrent->Destroy(0);
        sub_000000014005F1C0(&pSlot->tTag);
    }
    Value_14099C9A0* pValue = pSource->Get();
    if (!pValue)
        return pThis;
    Layout_14099C9A0 tLayout;
    pValue->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= sizeof(Slot_14099C9A0) && tLayout.nAlignment <= 8)
        pMemory = pSlot;
    else
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocatorVtbl_14099C9A0* pVtbl = *(AllocatorVtbl_14099C9A0**)pAllocator;
        AllocateFn_14099C9A0 pfnAllocate = pVtbl->pfnAllocate;
        pMemory = pfnAllocate(pAllocator, nSize, 0x10);
        if (pMemory != pSlot)
            pSlot->tTag.nValue = (unsigned long long)pMemory | 1;
    }
    pValue->CloneInto(pMemory);
    return pThis;
}

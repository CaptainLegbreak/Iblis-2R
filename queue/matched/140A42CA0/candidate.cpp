union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_140A42CA0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Reset();
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_140A42CA0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_140A42CA0()
    {
        Held_140A42CA0* pHeld = tTagged.bHeap ? (Held_140A42CA0*)(tTagged.nValue & ~1ull) : (Held_140A42CA0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Child_140A42CA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Item_140A42CA0
{
    char unk0x00[0x08];
    Child_140A42CA0* pChild;                // 0x08
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28
    char unk0x30[0x38 - 0x30];
    Slot_140A42CA0 tSlot;                   // 0x38

    Held_140A42CA0* GetHeld()
    {
        return tSlot.tTagged.bHeap ? (Held_140A42CA0*)(tSlot.tTagged.nValue & ~1ull) : (Held_140A42CA0*)&tSlot.tTagged;
    }
};

struct Pool_140A42CA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140A42CA0
{
    char unk0x00[0x10];
    Pool_140A42CA0* pPool;                  // 0x10
};

// Destroys an item and gives its memory back to the owner's pool.
// 0x0000000140A42CA0
void sub_0000000140A42CA0(Owner_140A42CA0* pThis, Item_140A42CA0* pItem)
{
    if (!pItem)
        return;
    if (pItem->p28 && pItem->GetHeld())
        pItem->GetHeld()->Reset();
    if (pItem->pChild)
    {
        pItem->pChild->Release();
        pItem->pChild = nullptr;
    }
    Pool_140A42CA0* pPool = pThis->pPool;
    pItem->tSlot.~Slot_140A42CA0();
    pPool->Free(pItem);
}

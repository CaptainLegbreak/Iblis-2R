union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1409CFFB0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Reset();
};

// A tagged slot with 32 bytes of inline storage; destroying it destroys the held object and resets the slot.
struct Slot_1409CFFB0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    ~Slot_1409CFFB0()
    {
        Held_1409CFFB0* pHeld = tTagged.bHeap ? (Held_1409CFFB0*)(tTagged.nValue & ~1ull) : (Held_1409CFFB0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Child_1409CFFB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Item_1409CFFB0
{
    char unk0x00[0x08];
    Child_1409CFFB0* pChild;                // 0x08
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28
    char unk0x30[0x38 - 0x30];
    Slot_1409CFFB0 tSlot;                   // 0x38

    Held_1409CFFB0* GetHeld()
    {
        return tSlot.tTagged.bHeap ? (Held_1409CFFB0*)(tSlot.tTagged.nValue & ~1ull) : (Held_1409CFFB0*)&tSlot.tTagged;
    }
};

struct Pool_1409CFFB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_1409CFFB0
{
    char unk0x00[0x10];
    Pool_1409CFFB0* pPool;                  // 0x10
};

// Destroys an item and gives its memory back to the owner's pool.
// 0x00000001409CFFB0
void sub_00000001409CFFB0(Owner_1409CFFB0* pThis, Item_1409CFFB0* pItem)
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
    Pool_1409CFFB0* pPool = pThis->pPool;
    pItem->tSlot.~Slot_1409CFFB0();
    pPool->Free(pItem);
}

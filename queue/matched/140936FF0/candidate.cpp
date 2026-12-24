// Sends the item to the owner's two lists (flags 1 and 9), then appends the second list's head to the slot array.
void sub_000000014090DBF0(void* pList, void* pItem, char nFlags);   // 0x000000014090DBF0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Head_140936FF0
{
    void* unk0x00;
    void* pValue;                           // 0x08
};

struct Owner_140936FF0
{
    char unk0x00[0x28];
    Head_140936FF0* pSecond;                // 0x28
    char unk0x30[0x08];
    void* pFirst;                           // 0x38
};

struct Object_140936FF0
{
    void* unk0x00;
    Owner_140936FF0* pOwner;                // 0x08
};

struct Slot_140936FF0
{
    void* pValue;                           // 0x00
    void* unk0x08;
    unsigned char bUsed;                    // 0x10
    unsigned char nState;                   // 0x11
    char unk0x12[0x30 - 0x12];
};

struct Slots_140936FF0
{
    unsigned int nCount;                    // 0x00
    char unk0x04[0x30 - 0x04];
    Slot_140936FF0 aSlots[1];               // 0x30
};

// 0x0000000140936FF0
void sub_0000000140936FF0(Object_140936FF0* pObject, void* pItem, Slots_140936FF0* pSlots)
{
    sub_000000014090DBF0(pObject->pOwner->pFirst, pItem, 1);
    sub_000000014090DBF0(pObject->pOwner->pSecond, pItem, 9);
    void* pValue = pObject->pOwner->pSecond->pValue;
    Slot_140936FF0* pSlot = &pSlots->aSlots[pSlots->nCount++];
    [&]() -> void
    {
        pSlot->pValue = pValue;
        pSlot->bUsed = 1;
        if (pSlot->nState == 2)
            pSlot->nState = 3;
        else
            pSlot->nState = 1;
    }();
}

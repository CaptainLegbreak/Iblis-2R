// Sends the item to the owner's two lists (flags 1 and 9), then appends the second list's head to the slot array.
void sub_0000000140980790(void* pList, void* pItem, char nFlags);   // 0x0000000140980790
// iblis: differs this unit's own view of the types; same registers and sizes

struct Head_1409A9C40
{
    void* unk0x00;
    void* pValue;                           // 0x08
};

struct Owner_1409A9C40
{
    char unk0x00[0x28];
    Head_1409A9C40* pSecond;                // 0x28
    char unk0x30[0x08];
    void* pFirst;                           // 0x38
};

struct Object_1409A9C40
{
    void* unk0x00;
    Owner_1409A9C40* pOwner;                // 0x08
};

struct Slot_1409A9C40
{
    void* pValue;                           // 0x00
    void* unk0x08;
    unsigned char bUsed;                    // 0x10
    unsigned char nState;                   // 0x11
    char unk0x12[0x30 - 0x12];
};

struct Slots_1409A9C40
{
    unsigned int nCount;                    // 0x00
    char unk0x04[0x30 - 0x04];
    Slot_1409A9C40 aSlots[1];               // 0x30
};

// 0x00000001409A9C40
void sub_00000001409A9C40(Object_1409A9C40* pObject, void* pItem, Slots_1409A9C40* pSlots)
{
    sub_0000000140980790(pObject->pOwner->pFirst, pItem, 1);
    sub_0000000140980790(pObject->pOwner->pSecond, pItem, 9);
    void* pValue = pObject->pOwner->pSecond->pValue;
    Slot_1409A9C40* pSlot = &pSlots->aSlots[pSlots->nCount++];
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

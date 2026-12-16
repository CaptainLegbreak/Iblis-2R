struct Item_140D5A4B0
{
    char unk0x00[0x80];
    float fValue;                       // 0x80
};
int sub_0000000140D95660(Item_140D5A4B0* pItem);   // 0x0000000140D95660

struct Slot_140D5A4B0
{
    Item_140D5A4B0* pItem;              // 0x00
    void* pExtra;                       // 0x08
};

struct Owner_140D5A4B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();
    char unk0x008[0x158 - 0x008];
    Slot_140D5A4B0* pSlots;             // 0x158
    unsigned long long nSlots;          // 0x160
};

// Sets the value (clamped to 0..1) of the item in the given slot and applies it; false if anything is missing or
// the apply fails.
// 0x0000000140D5A4B0
bool sub_0000000140D5A4B0(Owner_140D5A4B0* pOwner, unsigned int nSlot, float fValue)
{
    if (!pOwner->IsReady() || nSlot >= pOwner->nSlots)
        return false;
    Item_140D5A4B0* pItem = pOwner->pSlots[nSlot].pItem;
    if (!pItem)
        return false;
    float fLow = 0.0f > fValue ? 0.0f : fValue;
    pItem->fValue = 1.0f < fLow ? 1.0f : fLow;
    if (sub_0000000140D95660(pItem) != 0)
        return false;
    return true;
}

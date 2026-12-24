// One item instance, and what of it says that it changes its owner's skills.
struct ItemRecord_1402C7850
{
    char pad00[0x1C];
    int nFlag;                              // 0x1C
    char pad20[0xA0 - 0x20];
    void* pData;                            // 0xE0
};
struct ItemData_1402C7850
{
    char pad00[0x78];
    ItemRecord_1402C7850* pRecord;          // 0x78
};
struct Unit
{
    int type;                              // 0x00
    char pad04[0x88 - 0x04];
    ItemData_1402C7850* stats;              // 0x88
};
struct Unit_140236970;
struct Inventory;

void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
Unit* sub_000000014023FC80(Inventory* pInventory);   // 0x000000014023FC80
void sub_000000014020EEF0(void* pOwner, Unit* stats, int bEnable);   // 0x000000014020EEF0
struct Unit_14023D4E0;
int sub_000000014023D330(Unit_14023D4E0* pUnit);   // 0x000000014023D330
void* Weapon(void* pUnit);   // 0x000000014023B720

static inline Unit* First(Unit* pOwner)
{
    return sub_000000014023FBB0((Inventory*)sub_0000000140236970((Unit_140236970*)pOwner));
}
static inline Unit* Second(Unit* pOwner)
{
    return sub_000000014023FC80((Inventory*)sub_0000000140236970((Unit_140236970*)pOwner));
}

static inline void Toggle(Unit* pOwner, Unit* stats, int bEnable)
{
    if (stats && stats->stats && stats->stats->pRecord && stats->stats->pRecord->nFlag < 0 && stats->stats->pRecord->pData)
        sub_000000014020EEF0(pOwner, stats, bEnable);
}

// Switches the skills that come with the two items in hand: off for both when asked to clear, then on for the one in use
// and off for the other.
// 0x00000001402C7850
void sub_00000001402C7850(Unit* pOwner, int bClear)
{
    if (bClear)
    {
        Unit* pFirst = First(pOwner);
        Toggle(pOwner, pFirst, 0);
        Unit* pSecond = Second(pOwner);
        if (pSecond && pSecond != pFirst)
            Toggle(pOwner, pSecond, 0);
    }

    if (!sub_000000014023D330((Unit_14023D4E0*)pOwner))
        return;

    Unit* pUsed = (Unit*)Weapon(pOwner);
    Unit* pFirst = First(pOwner);
    if (!pUsed)
    {
        if (pFirst)
        {
            if (pOwner && pOwner->type == 1 && sub_000000014023D330((Unit_14023D4E0*)pOwner))
                Toggle(pOwner, pFirst, 0);
            else
                Toggle(pOwner, pFirst, 1);
        }
    }
    else if (pUsed == pFirst)
    {
        Unit* pSecond = Second(pOwner);
        Toggle(pOwner, pFirst, 1);
        Toggle(pOwner, pSecond, 0);
    }
    else
    {
        Toggle(pOwner, pUsed, 1);
        Toggle(pOwner, pFirst, 0);
    }
}

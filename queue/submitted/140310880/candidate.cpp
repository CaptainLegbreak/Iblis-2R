// One item instance, and what of it says that it changes its owner's skills.
struct ItemRecord_140310880
{
    char pad00[0x1C];
    int nFlag;                              // 0x1C
    char pad20[0xE0 - 0x20];
    void* pData;                            // 0xE0
};
struct ItemData_140310880
{
    char pad00[0x78];
    ItemRecord_140310880* pRecord;          // 0x78
};
struct Unit
{
    int type;                              // 0x00
    char pad04[0x88 - 0x04];
    ItemData_140310880* stats;              // 0x88
};
struct Unit_14027D6D0;
struct Inventory;

void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Unit* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
Unit* sub_0000000140286C40(Inventory* pInventory);   // 0x0000000140286C40
void sub_0000000140254D30(void* pOwner, Unit* stats, int bEnable);   // 0x0000000140254D30
struct Unit_1402844D0;
int sub_0000000140284320(Unit_1402844D0* pUnit);   // 0x0000000140284320
void* Weapon(void* pUnit);   // 0x00000001402826C0

static inline Unit* First(Unit* pOwner)
{
    return sub_0000000140286B70((Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pOwner));
}
static inline Unit* Second(Unit* pOwner)
{
    return sub_0000000140286C40((Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pOwner));
}

static inline void Toggle(Unit* pOwner, Unit* stats, int bEnable)
{
    if (stats && stats->stats && stats->stats->pRecord && stats->stats->pRecord->nFlag < 0 && stats->stats->pRecord->pData)
        sub_0000000140254D30(pOwner, stats, bEnable);
}

// Switches the skills that come with the two items in hand: off for both when asked to clear, then on for the one in use
// and off for the other.
// 0x0000000140310880
void sub_0000000140310880(Unit* pOwner, int bClear)
{
    if (bClear)
    {
        Unit* pFirst = First(pOwner);
        Toggle(pOwner, pFirst, 0);
        Unit* pSecond = Second(pOwner);
        if (pSecond && pSecond != pFirst)
            Toggle(pOwner, pSecond, 0);
    }

    if (!sub_0000000140284320((Unit_1402844D0*)pOwner))
        return;

    Unit* pUsed = (Unit*)Weapon(pOwner);
    Unit* pFirst = First(pOwner);
    if (!pUsed)
    {
        if (pFirst)
        {
            if (pOwner && pOwner->type == 1 && sub_0000000140284320((Unit_1402844D0*)pOwner))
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

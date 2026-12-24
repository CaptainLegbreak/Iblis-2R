typedef unsigned int uint32_t;

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x128 - 0x18];
    unsigned int secondaryFlags;            // 0x128
};

int sub_000000014022ED30(D2UnitStrc* pItem, D2UnitStrc* pUnit);   // 0x000000014022ED30
void sub_00000001402CF510(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402CF510
void sub_00000001402D2280(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline void SetSecondaryFlag_1402D4970(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

// Flags an item (item flag 0x10) and, when it is in mode 0 and 0x14022ED30 accepts it for the unit,
// runs the item and unit updates and sets the unit's secondary flags (2 as well for players).
// 0x00000001402D4970
void sub_00000001402D4970(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit)
{
    if (pItem)
    {
        if (pItem->dwUnitType == 4 && pItem->pItemData)
            pItem->pItemData->dwItemFlags |= 0x10;
        if (pItem->mode)
            return;
    }

    if (sub_000000014022ED30(pItem, pUnit))
    {
        sub_00000001402CF510(pGame->nItemsTxtVersion, pItem, pUnit, 0);
        sub_00000001402D2280(pGame, pUnit, 0);
        sub_0000000140262540(pUnit);
        if (pUnit)
        {
            SetSecondaryFlag_1402D4970(pUnit, 1);
            if (pUnit->dwUnitType == 0)
                SetSecondaryFlag_1402D4970(pUnit, 2);
        }
    }
}

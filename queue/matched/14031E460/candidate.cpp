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

int sub_0000000140275A00(D2UnitStrc* pItem, D2UnitStrc* pUnit);   // 0x0000000140275A00
void sub_00000001403184B0(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403184B0
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

inline void SetSecondaryFlag_14031E460(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

// Flags an item (item flag 0x10) and, when it is in mode 0 and 0x140275A00 accepts it for the unit,
// runs the item and unit updates and sets the unit's secondary flags (2 as well for players).
// 0x000000014031E460
void sub_000000014031E460(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit)
{
    if (pItem)
    {
        if (pItem->dwUnitType == 4 && pItem->pItemData)
            pItem->pItemData->dwItemFlags |= 0x10;
        if (pItem->mode)
            return;
    }

    if (sub_0000000140275A00(pItem, pUnit))
    {
        sub_00000001403184B0(pGame->nItemsTxtVersion, pItem, pUnit, 0);
        sub_000000014031BC80(pGame, pUnit, 0);
        sub_00000001402AA2B0(pUnit);
        if (pUnit)
        {
            SetSecondaryFlag_14031E460(pUnit, 1);
            if (pUnit->dwUnitType == 0)
                SetSecondaryFlag_14031E460(pUnit, 2);
        }
    }
}

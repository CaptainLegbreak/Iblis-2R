struct D2UnitStrc;
struct D2ItemTypeFlags
{
    unsigned char bOtherArmor;
    unsigned char bOtherWeapon;
    unsigned char bType2;
    unsigned char bType24;
    unsigned char bType25;
    unsigned char bType26;
    unsigned char bType27Or35;
    unsigned char bType15;
    unsigned char bType16;
    unsigned char bType19;
};

int ITEMS_GetPrimaryType(D2UnitStrc* pUnit); // 0x0000000140372C90
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType); // 0x0000000140373890

struct ItemTypeFilterEntry
{
    unsigned char bMatch;
    int nType;
};

// 0x00000001403D40D0
int ITEMMODS_MatchesItemTypeFlags(D2UnitStrc* hItem, const D2ItemTypeFlags* pFlags)
{
    const ItemTypeFilterEntry aEntries[] =
    {
        {pFlags->bType2, 2},
        {pFlags->bType24, 24},
        {pFlags->bType25, 25},
        {pFlags->bType26, 26},
        {pFlags->bType27Or35, 27},
        {pFlags->bType27Or35, 35},
        {pFlags->bType15, 15},
        {pFlags->bType16, 16},
        {pFlags->bType19, 19},
    };

    const int nType = ITEMS_GetPrimaryType(hItem);
    if (pFlags->bOtherWeapon && ITEMS_CheckItemTypeId(hItem, 45))
    {
        if (static_cast<unsigned int>(nType) - 24u > 3u && nType != 35)
            return 1;
    }
    if (pFlags->bOtherArmor && ITEMS_CheckItemTypeId(hItem, 50))
    {
        if (nType != 2 && nType != 15 && nType != 16 && nType != 19)
            return 1;
    }
    for (unsigned int i = 0; i < 9; ++i)
    {
        if (nType == aEntries[i].nType && aEntries[i].bMatch)
            return 1;
    }
    return 0;
}

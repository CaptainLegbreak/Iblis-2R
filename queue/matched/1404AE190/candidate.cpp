struct MonsterData_1404AE190
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    MonsterData_1404AE190* pMonsterData;    // 0x10
};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_00000001402278A0(D2UnitStrc* unit);   // 0x00000001402278A0

struct Tile_1404AE190
{
    char unk0x00[0x28];
    int nId;                                // 0x28
};
Tile_1404AE190* sub_00000001401F73B0(D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit);   // 0x00000001401F73B0

struct Tokens_1404AE190;
const char* sub_00000001404ADFB0(Tokens_1404AE190* pTokens, int nUnitType, int nClassId);   // 0x00000001404ADFB0
const char* sub_00000001404AE2C0(Tokens_1404AE190* pTokens, D2UnitStrc* pUnit);   // 0x00000001404AE2C0

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}

// Returns the graphics token for a unit: gold piles by size, items by their own token, tiles by their id, and two
// monsters that use another monster's look unless they are champions.
// 0x00000001404AE190
const char* sub_00000001404AE190(Tokens_1404AE190* pTokens, D2UnitStrc* pUnit, int nUnitType, int nClassId)
{
    if (nUnitType == 4)
    {
        switch (sub_00000001402278A0(pUnit))
        {
        case 0:
            return "gold/gold_small";
        case 1:
            return "gold/gold_medium";
        case 2:
            return "gold/gold_large";
        case 3:
            return "gold/gold_xlarge";
        }
        const char* szToken = sub_00000001404AE2C0(pTokens, pUnit);
        if (szToken)
            return szToken;
    }
    else if (nUnitType == 5)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        Tile_1404AE190* pTile = sub_00000001401F73B0(pRoom, pUnit);
        return sub_00000001404ADFB0(pTokens, nUnitType, pTile->nId);
    }
    else if (nUnitType == 1)
    {
        if (nClassId == 0x2DF)
        {
            if (!MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
                return sub_00000001404ADFB0(pTokens, 1, 0x187);
        }
        else if (nClassId == 0x2E0)
        {
            if (!MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
                return sub_00000001404ADFB0(pTokens, 1, 9);
        }
    }
    return sub_00000001404ADFB0(pTokens, nUnitType, nClassId);
}

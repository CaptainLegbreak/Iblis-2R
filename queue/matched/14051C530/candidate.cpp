struct MonsterData_14051C530
{
    char unk0x00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    MonsterData_14051C530* pMonsterData;    // 0x10
};
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_000000014026E730(D2UnitStrc* unit);   // 0x000000014026E730

struct Tile_14051C530
{
    char unk0x00[0x28];
    int nId;                                // 0x28
};
Tile_14051C530* sub_000000014023C3D0(D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit);   // 0x000000014023C3D0

struct Tokens_14051C530;
const char* sub_000000014051C350(Tokens_14051C530* pTokens, int nUnitType, int nClassId);   // 0x000000014051C350
const char* sub_000000014051C660(Tokens_14051C530* pTokens, D2UnitStrc* pUnit);   // 0x000000014051C660

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}

// Returns the graphics token for a unit: gold piles by size, items by their own token, tiles by their id, and two
// monsters that use another monster's look unless they are champions.
// 0x000000014051C530
const char* sub_000000014051C530(Tokens_14051C530* pTokens, D2UnitStrc* pUnit, int nUnitType, int nClassId)
{
    if (nUnitType == 4)
    {
        switch (sub_000000014026E730(pUnit))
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
        const char* szToken = sub_000000014051C660(pTokens, pUnit);
        if (szToken)
            return szToken;
    }
    else if (nUnitType == 5)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        Tile_14051C530* pTile = sub_000000014023C3D0(pRoom, pUnit);
        return sub_000000014051C350(pTokens, nUnitType, pTile->nId);
    }
    else if (nUnitType == 1)
    {
        if (nClassId == 0x2DF)
        {
            if (!MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
                return sub_000000014051C350(pTokens, 1, 0x187);
        }
        else if (nClassId == 0x2E0)
        {
            if (!MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
                return sub_000000014051C350(pTokens, 1, 9);
        }
    }
    return sub_000000014051C350(pTokens, nUnitType, nClassId);
}

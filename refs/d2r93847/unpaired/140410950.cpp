// 0x0000000140410950  Source/D2Game/Player/PlrMsgCheats.cpp
// The "stamina" cheat handler (D2R-only): levels the player up to its argument, read as a number (capped at the
// class's maximum level, 0x140300C70): each level sets the experience (stat 13) to the next level's threshold (stat
// 30), stat 29 to the step, and levels up (0x14052DA30). Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
int sub_0000000140300C70(unsigned char nDataSet, int nClassId);   // 0x0000000140300C70
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
void sub_000000014052DA30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014052DA30

// 0x0000000140410950
int PLRMSGCHEATS_CheatStamina(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nLevel = sub_00000001412DA3A4(szArgs);
    int nLevels = nLevel - STATLIST_UnitGetStatValue(pPlayer, 12, 0);
#line 4930 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    if (nLevel > sub_0000000140300C70(pGame->nDataSet, UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__)))
    {
#line 4932 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
        nLevels = sub_0000000140300C70(pGame->nDataSet, UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__)) - STATLIST_UnitGetStatValue(pPlayer, 12, 0);
    }

    for (int i = 0; i < nLevels; ++i)
    {
        const int nNext = STATLIST_GetUnitBaseStat(pPlayer, 30, 0);
        const int nStep = nNext - STATLIST_GetUnitBaseStat(pPlayer, 13, 0);
        STATLIST_SetUnitStat(pPlayer, 13, nNext, 0);
        STATLIST_SetUnitStat(pPlayer, 29, nStep, 0);
        sub_000000014052DA30(pGame, pPlayer);
    }

    return 1;
}

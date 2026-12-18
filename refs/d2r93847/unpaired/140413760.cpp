// 0x0000000140413760  Source/D2Game/Player/PlrMsgCheats.cpp
// The "desecrate" cheat handler (D2R-only): reads a unit type (0 to 5) and id from its arguments, then up to three
// numbers (missing ones are 13, 0 and 0), and passes them to 0x1404186F0 with the player and that server unit.
// Refused without a type, with an id of -1 or when the unit does not exist. Handler signature as the cheat table's
// other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
int sub_00000001404186F0(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nArg1, int nArg2, int nArg3);   // 0x00000001404186F0

// 0x0000000140413760
int PLRMSGCHEATS_CheatDesecrate(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szBuffer[256];
    sub_0000000141227840(szBuffer, sizeof(szBuffer), szArgs);
    const char* szToken = strtok(szBuffer, " =,");
    if (!szToken)
    {
        return 0;
    }

    const int nUnitType = sub_00000001412DA3A4(szToken);
    szToken = strtok(nullptr, " ,");
    const int nUnitId = szToken ? sub_00000001412DA3A4(szToken) : 0;
    szToken = strtok(nullptr, " ,");
    if (static_cast<unsigned int>(nUnitType) > 5 || nUnitId == -1)
    {
        return 0;
    }

    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pGame, nUnitType, nUnitId);
    if (!pUnit)
    {
        return 0;
    }

    const int nArg1 = szToken ? sub_00000001412DA3A4(szToken) : 13;
    szToken = strtok(nullptr, " ,");
    const int nArg2 = szToken ? sub_00000001412DA3A4(szToken) : 0;
    szToken = strtok(nullptr, " ,");
    const int nArg3 = szToken ? sub_00000001412DA3A4(szToken) : 0;
    return sub_00000001404186F0(pGame, pPlayer, pUnit, nArg1, nArg2, nArg3);
}

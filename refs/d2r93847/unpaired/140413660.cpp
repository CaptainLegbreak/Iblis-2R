// 0x0000000140413660  Source/D2Game/Player/PlrMsgCheats.cpp
// The "debugdamageunit" cheat handler (D2R-only): reads up to three numbers from its arguments (separated by spaces
// or commas; missing ones are 0) and passes them to 0x1404186F0 with the player as both units; refused without
// any. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_00000001404186F0(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nArg1, int nArg2, int nArg3);   // 0x00000001404186F0

// 0x0000000140413660
int PLRMSGCHEATS_CheatDebugdamageunit(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szBuffer[256];
    sub_0000000141227840(szBuffer, sizeof(szBuffer), szArgs);
    const char* szToken = strtok(szBuffer, " ,");
    if (!szToken)
    {
        return 0;
    }

    const int nArg1 = sub_00000001412DA3A4(szToken);
    szToken = strtok(nullptr, " ,");
    const int nArg2 = szToken ? sub_00000001412DA3A4(szToken) : 0;
    szToken = strtok(nullptr, " ,");
    const int nArg3 = szToken ? sub_00000001412DA3A4(szToken) : 0;
    return sub_00000001404186F0(pGame, pPlayer, pPlayer, nArg1, nArg2, nArg3);
}

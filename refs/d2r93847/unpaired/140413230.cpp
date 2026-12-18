// 0x0000000140413230  Source/D2Game/Player/PlrMsgCheats.cpp
// The "vfxlabels" cheat handler (D2R-only): sends the game's version line ("Diablo 2 Client v1.17.91923") through
// 0x1404F21E0. Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0

// 0x0000000140413230
int PLRMSGCHEATS_CheatVfxlabels(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szVersion[64];
    SStrPrintf(szVersion, sizeof(szVersion), "Diablo 2 %s v1.%02d.%d", "Client", 17, 91923);
    szVersion[sizeof(szVersion) - 1] = '\0';
    sub_00000001404F21E0(pGame, szVersion, 1);
    return 1;
}

// 0x0000000140413320  Source/D2Game/Player/PlrMsgCheats.cpp
// The cheat table's "setdupeall" entry (D2R-only): reports three cheat settings (gbCheatsEnabled, sgfSpawnMode,
// sgfSaveCheatItems) as TRUE or FALSE through 0x1404F21E0. Handler signature as the cheat table's other entries use
// it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;

extern int g_0000000142AA604C;   // 0x0000000142AA604C
extern int gbMultiUnique;   // 0x0000000142AA6050
extern bool g_000000014238CFDA;   // 0x000000014238CFDA

int SStrPrintf(char* szDest, unsigned long long nMaxCount, const char* szFormat, ...);   // 0x000000014123E050
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0

// 0x0000000140413320
int PLRMSGCHEATS_CheatSetdupeall(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szMessage[256];
    SStrPrintf(szMessage, sizeof(szMessage), "gbCheatsEnabled = %s", g_0000000142AA604C ? "TRUE" : "FALSE");
    sub_00000001404F21E0(pGame, szMessage, 1);
    SStrPrintf(szMessage, sizeof(szMessage), "sgfSpawnMode = %s", gbMultiUnique ? "TRUE" : "FALSE");
    sub_00000001404F21E0(pGame, szMessage, 1);
    SStrPrintf(szMessage, sizeof(szMessage), "sgfSaveCheatItems = %s", g_000000014238CFDA ? "TRUE" : "FALSE");
    sub_00000001404F21E0(pGame, szMessage, 1);
    return 1;
}

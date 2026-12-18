// 0x00000001404135D0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "perfteststart" cheat handler (D2R-only): stores its argument, read as a number, in the game (+0x12C) and runs
// a performance test with a 16 KB buffer. D2RLoader redirected that call into D2RCore (its original callee is
// unknown): sub_00000001404135D0_Unknown stands for it. Handler signature as the cheat table's other entries use it:
// (game, player, arguments).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x12C];
    int nPerfTestValue;                              // +0x12C
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
void sub_00000001404135D0_Unknown(D2GameStrc* pGame, D2UnitStrc* pPlayer, char* pBuffer, int* pLength, int nBufferSize, int nArg);

// 0x00000001404135D0
int PLRMSGCHEATS_CheatPerfteststart(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szBuffer[0x4000];
    int nLength = 0;
    pGame->nPerfTestValue = sub_00000001412DA3A4(szArgs);
    sub_00000001404135D0_Unknown(pGame, pPlayer, szBuffer, &nLength, sizeof(szBuffer), 0);
    return 1;
}

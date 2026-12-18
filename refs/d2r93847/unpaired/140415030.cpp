// 0x0000000140415030  Source/D2Game/Player/PlrMsgCheats.cpp
// The "heraldspawn" cheat handler (D2R-only): lowers the game's herald counter (+0x1A5C0) to its argument, read as a
// number and capped at the limit 0x14035BCE0 gives; at or above the counter (and with a limit) it sets the counter to
// one less and spawns now (0x140498470). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1A5C0 - 0x107];
    unsigned int nHeraldCounter;                     // +0x1A5C0
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
unsigned int sub_000000014035BCE0(unsigned char nDataSet, unsigned char nDifficulty);   // 0x000000014035BCE0
void sub_0000000140498470(D2GameStrc* pGame);   // 0x0000000140498470

// 0x0000000140415030
int PLRMSGCHEATS_CheatHeraldspawn(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const unsigned int nMax = sub_000000014035BCE0(pGame->nDataSet, pGame->nDifficulty);
    unsigned int nValue = sub_00000001412DA3A4(szArgs);
    if (nValue > nMax)
    {
        nValue = nMax;
    }

    if (nValue < pGame->nHeraldCounter)
    {
        pGame->nHeraldCounter = nValue;
    }
    else if (nMax)
    {
        pGame->nHeraldCounter = nValue - 1;
        sub_0000000140498470(pGame);
    }

    return 1;
}

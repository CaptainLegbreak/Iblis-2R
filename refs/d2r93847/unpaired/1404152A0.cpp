// 0x00000001404152A0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "treasureroller" cheat handler (D2R-only): sets the game's treasure roll count (+0x1A5C4) to its argument, read as
// a number, at least 1 and at most the limit 0x14035BCC0 gives for the data set and difficulty. Handler signature as
// the cheat table's other entries use it: (game, player, arguments).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1A5C4 - 0x107];
    int nTreasureRolls;                              // +0x1A5C4
};

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_000000014035BCC0(unsigned char nDataSet, unsigned char nDifficulty);   // 0x000000014035BCC0

// 0x00000001404152A0
int PLRMSGCHEATS_CheatTreasureroller(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nMax = sub_000000014035BCC0(pGame->nDataSet, pGame->nDifficulty);
    const int nRolls = sub_00000001412DA3A4(szArgs);
    if (nRolls < 1)
    {
        pGame->nTreasureRolls = 1;
    }
    else
    {
        pGame->nTreasureRolls = nRolls > nMax ? nMax : nRolls;
    }

    return 1;
}

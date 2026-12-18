// Debug.cpp: the quest data of a player unit (type, id) in the first game, for the game's difficulty.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

D2GameStrc* sub_0000000140405790();   // 0x0000000140405790
// iblis: differs the verified body leaves the cached first-game lookup in rax and this caller uses it as the game
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240

// 0x0000000140429090
D2BitBufferStrc* sub_0000000140429090(int nUnitType, int nUnitGUID)
{
    D2GameStrc* pGame = sub_0000000140405790();
#line 114 "D2Game\\src\\Debug\\Debug.cpp"
    D2_ASSERT(pGame);
    if (!pGame)
    {
        return nullptr;
    }
    return UNITS_GetPlayerData(SUNIT_GetServerUnit(pGame, nUnitType, nUnitGUID))->pQuestData[pGame->nDifficulty];
}

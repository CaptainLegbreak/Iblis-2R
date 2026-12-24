#include "D2Assert.h"
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};
struct MonStats_140463B30
{
    char unk0x00[0x90];
    short wAiParam[3];                      // 0x90 (one per difficulty)
};
struct AiTick_140463B30
{
    char unk0x00[0x28];
    MonStats_140463B30* pMonStats;          // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange {int mode;D2UnitStrc*unit,*target;int x,y;unsigned char direction,event;unsigned short pad22;int velocity;unsigned char distance,pad29;unsigned short pad2A;};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc*,int,SlotState_14038CB80*); // 0x000000014038CB80
int sub_000000014038C4A0(D2GameStrc*,ModeChange*,int); // 0x000000014038C4A0
// iblis: differs actual42CB20 tests the int result, as exact3896E0 documents; this caller discards it.
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0

inline unsigned long long ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return lSeed;
}

// Monster AI step: with the monster's per-difficulty chance it goes into mode 4 (no target); otherwise it idles for
// 15 frames.
// 0x0000000140463B30
void sub_0000000140463B30(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_140463B30* pAiTick)
{
    MonStats_140463B30* pMonStats = pAiTick->pMonStats;
    const unsigned char nDifficulty = pAiTick->nDifficulty;
    D2_ASSERT(pUnit);
    if ((int)((unsigned int)ITEMS_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStats->wAiParam[nDifficulty])
    {
        ModeChange tChange;
        sub_000000014038CB80(pUnit, 4, reinterpret_cast<SlotState_14038CB80*>(&tChange));
        tChange.target = nullptr;
        sub_000000014038C4A0(pGame, &tChange, 1);
    }
    else
    {
        sub_00000001403D47E0(pGame, pUnit, 15);
    }
}

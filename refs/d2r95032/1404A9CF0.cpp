#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                      // 0x00
    unsigned int nHighSeed;                     // 0x04
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    pSeed->nLowSeed = (unsigned int)n;
    return (unsigned int)n;
}

struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};

__forceinline unsigned int ITEMS_RollRandomNumber(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SEED_RollRandomNumber(&pUnit->pSeed);
}

struct D2GameStrc;
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0

struct D2MonStatsTxt_1404A9CF0
{
    char unk0x00[0x90];
    short wAiParam[2][3];                   // 0x90
};

struct D2AiTickParamStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x24 - 0x18];
    int bCombat;                            // 0x24
    D2MonStatsTxt_1404A9CF0* pMonstatsTxt;  // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};

// AI think: in combat, attacks the target when the roll is under the first AI parameter, else idles for the second;
// out of combat idles 40 frames.
// 0x00000001404A9CF0
void sub_00000001404A9CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt_1404A9CF0* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    if (pAiTickParam->bCombat)
    {
        if ((int)(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            ModeChange tModeChange;
            sub_00000001403E5120(pUnit, 4, (SlotState_1403E5120*)&tModeChange);
            tModeChange.target = pTarget;
            sub_00000001403E4A40(pGame, &tModeChange, 1);
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, 40);
}

#include "D2Assert.h"
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char unk0x000[0x28];
    D2SeedStrc pSeed;                       // 0x028
};
struct SlotState_14038CB80
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nUnknown20;               // 0x20
    unsigned char nState;                   // 0x21
    unsigned short nUnknown22;              // 0x22
    unsigned int nUnknown24;                // 0x24
    unsigned char nUnknown28;               // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short nUnknown2A;              // 0x2A
    unsigned int nUnknown2C;                // 0x2C
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, SlotState_14038CB80* pInfo, int n);   // 0x000000014038C4A0
// iblis: differs the same 48-byte record, under the name its builder gives it
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, unsigned short nFlags);   // 0x00000001403D4A30
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x00000001403D47E0

struct MonStats_14044BDD0
{
    char pad000[0x90];
    short aAttackChance[3];                 // 0x90
    short aDelay[3];                        // 0x96
    short aSlotChance[3];                   // 0x9C
};
struct Args_14044BDD0
{
    char pad00[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char pad18[0xC];
    int bUseSlot;                           // 0x24
    MonStats_14044BDD0* pMonStats;          // 0x28
    char pad30[0xC];
    unsigned char nDifficulty;              // 0x3C
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ULL * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// Monster AI: rolls d100; with the slot option it starts slot 4 on the target when the roll is under the slot chance,
// otherwise it attacks when the roll is under the attack chance; else it waits.
// 0x000000014044BDD0
void sub_000000014044BDD0(D2GameStrc* pGame, D2UnitStrc* pUnit, Args_14044BDD0* pArgs)
{
    D2UnitStrc* pTarget = pArgs->pTarget;
    D2_ASSERT(pUnit);
    MonStats_14044BDD0* pMonStats = pArgs->pMonStats;
    unsigned char nDifficulty = pArgs->nDifficulty;
    unsigned int nRoll = SEED_RollRandomNumber(&pUnit->pSeed);
    if (pArgs->bUseSlot)
    {
        if ((int)(nRoll % 100) < pMonStats->aSlotChance[nDifficulty])
        {
            SlotState_14038CB80 tState;
            sub_000000014038CB80(pUnit, 4, &tState);
            tState.pTarget = pTarget;
            sub_000000014038C4A0(pGame, &tState, 1);
            return;
        }
    }
    else if ((int)(nRoll % 100) < pMonStats->aAttackChance[nDifficulty])
    {
        sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, pMonStats->aDelay[nDifficulty]);
}

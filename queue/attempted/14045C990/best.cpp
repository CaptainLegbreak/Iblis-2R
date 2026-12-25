#include "D2Assert.h"
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Extra_14045C990
{
    char pad00[0x20];
    int nState;                             // 0x20
};
struct MonsterData_14045C990
{
    char pad00[0x38];
    Extra_14045C990* pExtra;                 // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0x0C];
    MonsterData_14045C990* pMonsterData;     // 0x10
    char pad18[0x10];
    D2SeedStrc tSeed;                       // 0x28
};
struct D2GameStrc;
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};
struct ModeChange
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nArg3);   // 0x000000014038C4A0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30

inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    const unsigned long long nSeed = pUnit->tSeed.nHighSeed + 0x6AC690C5ull * pUnit->tSeed.nLowSeed;
    pUnit->tSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    pUnit->tSeed.nLowSeed = (unsigned int)nSeed;
    return pUnit->tSeed.nLowSeed;
}
inline int Percent_14045C990(D2UnitStrc* pUnit) { return AI_RollUnitSeed(pUnit) % 100; }
inline void Attack_14045C990(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode)
{
    ModeChange tChange;
    sub_000000014038CB80(pUnit, nMode, &tChange);
    tChange.pUnit = pTarget;
    sub_000000014038C4A0(pGame, &tChange, 1);
}
inline Extra_14045C990* GetExtra_14045C990(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1) return nullptr; MonsterData_14045C990* p = pUnit->pMonsterData; if (!p) return nullptr; return p->pExtra;
}
inline void Walk(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags) { sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags); }
inline void SetState(D2UnitStrc* pUnit, int n) { GetExtra_14045C990(pUnit)->nState = n; }
inline void Walk2(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nState, unsigned short nFlags) { GetExtra_14045C990(pUnit)->nState = nState; sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags); }

// What the monster does next: near a target it hits or waits, else it walks there at a chance.
// 0x000000014045C990
void sub_000000014045C990(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick)
{
    D2UnitStrc* pTarget = pTick->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pRecord = pTick->pMonstatsTxt;
    const unsigned char nDifficulty = pTick->nDifficulty;
    if (pTick->bCombat)
    {
        if (Percent_14045C990(pUnit) < pRecord->wAiParam[0][nDifficulty])
        {
            Attack_14045C990(pGame, pUnit, pTarget, 4);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, pRecord->wAiParam[1][nDifficulty]);
        return;
    }
    if (Percent_14045C990(pUnit) < pRecord->wAiParam[2][nDifficulty])
    {
        GetExtra_14045C990(pUnit)->nState = 13;
        sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, 7);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, pRecord->wAiParam[3][nDifficulty]);
}

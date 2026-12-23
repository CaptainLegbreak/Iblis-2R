#include "D2Assert.h"
struct Game;
struct D2UnitStrc;
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct MonsterData_140441150 { char pad00[0x70]; int nAnimMode; };
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    char pad08[0x8];
    MonsterData_140441150* pMonsterData;    // 0x10
    char pad18[0x10];
    D2SeedStrc pSeed;                       // 0x28
};
struct AiParams_140441150 { char pad00[0x44]; int bCharged; };
struct AiTick_140441150
{
    AiParams_140441150* pParams;            // 0x00
    char pad08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char pad18[0x8];
    int nDistance;                          // 0x20
};
void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
struct D2GameStrc;
int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
void sub_000000014042C5B0(Game* game, Unit* unit, int delay);   // 0x14042C5B0
void sub_0000000140441530(Game* pGame, Unit* pUnit, AiParams_140441150* pParams, int nParam);   // 0x0000000140441530
// iblis: differs this unit names the AI types it needs

inline unsigned int Roll_140441150(Unit* unit)
{
    unsigned long long next = (unsigned long long)unit->pSeed.nLowSeed * 0x6AC690C5ull + unit->pSeed.nHighSeed;
    unit->pSeed.nLowSeed = (unsigned int)next;
    unit->pSeed.nHighSeed = (unsigned int)(next >> 32);
    return (unsigned int)next;
}

inline bool IsBusy_140441150(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1 || !pUnit->pMonsterData)
        return false;
    switch (pUnit->pMonsterData->nAnimMode)
    {
    case 3:
    case 19:
        return true;
    }
    return false;
}

// Monster AI: while the monster is in mode 3 or 19, or the target is closer than 4, runs the close-range step; from
// beyond 10 it charges once; otherwise 30% of the time it uses its skill and sometimes allows another charge.
// 0x0000000140441150
void sub_0000000140441150(Game* pGame, Unit* pUnit, AiTick_140441150* pTick)
{
    D2UnitStrc* pTarget = pTick->pTarget;
    int nDistance = pTick->nDistance;
    if (!IsBusy_140441150(pUnit) && nDistance >= 4)
    {
        AiParams_140441150* pParams = pTick->pParams;
        if (nDistance > 10 && !pParams->bCharged)
        {
            pParams->bCharged = 1;
            sub_000000014042D400(pGame, pUnit, pTarget, 12, 0);
            return;
        }
        D2_ASSERT(pUnit);
        if ((unsigned char)Roll_140441150(pUnit) < 77)
        {
            sub_000000014042CEE0((D2GameStrc*)pGame, (D2UnitStrc*)pUnit, 4);
            return;
        }
        if ((unsigned char)Roll_140441150(pUnit) < 26)
            pParams->bCharged = 0;
    }
    else
    {
        sub_0000000140441530(pGame, pUnit, pTick->pParams, 0);
    }
    sub_000000014042C5B0(pGame, pUnit, 10);
}

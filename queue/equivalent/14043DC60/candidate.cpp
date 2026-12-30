#include "D2Assert.h"

struct D2UnitStrc;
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
    char unk0x50[0x10];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                   // 0x68
    int dwOwnerTypeEx;                     // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
    char unk0x38[0x68 - 0x38];
    int nAiSpecialState;                    // 0x68
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
};
struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitId, int nUnitType);   // 0x000000014032BC80
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660

typedef long long DIFF;
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl && pAiControl->pGame)
            return SUNIT_GetServerUnit(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
inline int Param(D2MonStatsTxt* pTxt, int n, DIFF nDifficulty) { return pTxt->wAiParam[n][nDifficulty]; }
inline int UNITS_GetMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
inline int MONSTERS_GetSpecialState(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nAiSpecialState;
    return 1;
}
inline bool MONSTERS_IsAttracted(D2UnitStrc* pUnit)
{
    const int nState = MONSTERS_GetSpecialState(pUnit);
    return nState == 3 || nState == 19;
}
inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}
inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline bool IsPower(int n) { return ((n - 1) & n) == 0; }
inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

inline int Near(D2SeedStrc* pSeed, int nPos, int nDistance) { return nPos + SEED_RollLimited(pSeed, 2 * nDistance) - nDistance; }
inline void GetNear(D2UnitStrc* pUnit, D2SeedStrc* pSeed, int nDistance, int* pX, int* pY)
{
    *pX = CLIENTS_GetUnitX(pUnit) + SEED_RollLimited(pSeed, 2 * nDistance) - nDistance;
    *pY = CLIENTS_GetUnitY(pUnit) + SEED_RollLimited(pSeed, 2 * nDistance) - nDistance;
}

// Drops something on its owner every so many frames, within a distance that is halved while the owner walks; between two throws it waits.
// 0x000000014043DC60
void sub_000000014043DC60(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonstatsTxt = pAiTickParam->pMonstatsTxt;
    const DIFF nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    int nDistance = Param(pMonstatsTxt, 0, nDifficulty);
    const int bWalks = UNITS_GetMode(pOwner) == 3;
    if (bWalks)
        nDistance /= 2;
    if (pAiControl->dwAiParam[0] >= pGame->frame && !bWalks && !MONSTERS_IsAttracted(pUnit))
    {
        sub_00000001403D47E0(pGame, pUnit, Param(pMonstatsTxt, 1, nDifficulty));
        return;
    }
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    const int nX = CLIENTS_GetUnitX(pOwner) + SEED_RollLimited(pSeed, 2 * nDistance) - nDistance;
    const int nY = CLIENTS_GetUnitY(pOwner) + SEED_RollLimited(pSeed, 2 * nDistance) - nDistance;
UseSkill((Game*)pGame, (Unit*)pUnit, 9, 292, nullptr, nX, nY, 0);
    pAiControl->dwAiParam[0] = Param(pMonstatsTxt, 1, nDifficulty) + pGame->frame;
}

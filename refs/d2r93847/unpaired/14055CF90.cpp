// 0x000000014055CF90  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo062_BonePrison (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO (MIT):
// rings the target with twelve bone segments. The first one spawned is owned by the caster and leads the rest;
// each segment remembers the caster and faces the target.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc;

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* SKILLS_SpawnBonePrisonPet(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSkillId, int nSkillLevel, int nPassiveArg);   // 0x000000014055FD60
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2);   // 0x00000001404A5800
void sub_00000001404A4FC0(D2GameStrc*, D2UnitStrc* pLeader, D2UnitStrc* pMinion);   // 0x00000001404A4FC0
void sub_000000014034EF50(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014034EF50
int PATH_GetDirectionBetweenPoints(int nFromX, int nFromY, int nToX, int nToY);   // 0x0000000140380B50
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140341800(D2DynamicPathStrc* pPath, unsigned char nDirection);   // 0x0000000140341800

static const int gnBonePrisonOffsetX[12] = { -1, 1, 3, 4, 4, 3, -1, 1, -3, -4, -4, -3 };
static const int gnBonePrisonOffsetY[12] = { -4, -4, -3, -1, 1, 3, 4, 4, 3, -1, 1, -3 };

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014055CF90
int SKILLS_SrvDo062_BonePrison(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nTargetX;
    int nTargetY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2UnitStrc* pOwner = nullptr;
    for (int i = 0; i < 12; ++i)
    {
        D2UnitStrc* pPet = SKILLS_SpawnBonePrisonPet(pGame, pUnit, nTargetX + gnBonePrisonOffsetX[i], nTargetY + gnBonePrisonOffsetY[i], nSkillId, nSkillLevel, GetUnitCastId(pUnit));
        if (pPet)
        {
            if (!pOwner)
            {
                pOwner = pPet;
                const int nCasterType = UNITS_GetUnitType(pUnit);
#line 2442 "D2Game\\src\\Skills\\SkillNec.cpp"
                const int nCasterId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
                sub_00000001404A5800(pGame, pPet, nCasterId, nCasterType, 0, 1);
            }
            else
            {
                const int nLeaderType = UNITS_GetUnitType(pOwner);
#line 2446 "D2Game\\src\\Skills\\SkillNec.cpp"
                const int nLeaderId = UNITS_GetUnitId(pOwner, __FILE__, __LINE__);
                sub_00000001404A5800(pGame, pPet, nLeaderId, nLeaderType, 0, 0);
                sub_00000001404A4FC0(pGame, pOwner, pPet);
            }

            sub_000000014034EF50(pPet, pUnit);
            const int nToY = nTargetY;
            const int nToX = nTargetX;
            const int nFromY = UNITS_GetClientY(pPet);
            const int nFromX = UNITS_GetClientX(pPet);
            const int nDirection = PATH_GetDirectionBetweenPoints(nFromX, nFromY, nToX, nToY);
            D2DynamicPathStrc* pPath = sub_000000014034AE80(pPet);
            sub_0000000140341800(pPath, static_cast<unsigned char>(nDirection));
        }
    }

    return 1;
}

// 0x000000014057DC60  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvSt54_DiabRun (1.14d 0x005CD2C0, SkillMonst.cpp). D2R stores the target's type
// and id in the skill directly and reaches the path through an accessor.
#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2SkillStrc
{
    char _unk0x00[0x2C];
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit);   // 0x0000000140342920
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50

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

// 0x000000014057DC60
int sub_000000014057DC60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    SKILLS_SetFlags(pSkill, 0);
    pSkill->nParam3 = UNITS_GetUnitType(pTarget);
#line 1835 "D2Game\\src\\Skills\\SkillMonst.cpp"
    pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    PATH_SetTargetUnit(sub_000000014034AE80(pUnit), nullptr);
    const int nY = UNITS_GetClientY(pTarget);
    const int nX = UNITS_GetClientX(pTarget);
    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    PATH_SetTargetPoint(pPath, nX, nY);
    return 1;
}

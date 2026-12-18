#include "D2Assert.h"

struct D2GameStrc;
struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nGameX;
    int nGameY;
};
struct D2UnitStrc
{
    unsigned int dwUnitType;
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};
struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;
    int nParam2;
};

int PATH_GetXPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath); // 0x0000000140341A30
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit); // 0x000000014034BA40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit); // 0x000000014048FE20

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5: return pUnit->pStaticPath->nGameX;
    default: return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}
inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5: return pUnit->pStaticPath->nGameY;
    default: return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014057DAC0
int SKILLMONST_StoreTargetPosition(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    pSkill->nParam1 = UNITS_GetClientX(pTarget);
    pSkill->nParam2 = UNITS_GetClientY(pTarget);
    return 1;
}

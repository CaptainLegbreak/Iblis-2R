// 0x00000001402B5930  D2Client\src\Skills\SkillsWar.cpp
// D2R-only (Warlock). When the unit's skill target is a monster, passes the target's position and class to
// 0x1402B0180; else 0. The position reads are CmnAccess.h's inline accessors (as in 0x1405D2970).

struct D2DynamicPathStrc;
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

D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int sub_00000001402B0180(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nX, int nY, int nClassId);   // 0x00000001402B0180

// 0x00000001402B5930
int sub_00000001402B5930_UseOnTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = sub_000000014009A570_GetSkillTarget(pUnit);
    if (!pTarget || UNITS_GetUnitType(pTarget) != 1)
    {
        return 0;
    }

    int nX;
    switch (static_cast<int>(pTarget->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pTarget->pStaticPath->nX;
        break;
    default:
        nX = pTarget->pDynamicPath ? PATH_GetXPosition(pTarget->pDynamicPath) : 0;
        break;
    }

    int nY = 0;
    switch (pTarget->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pTarget->pStaticPath->nY;
        break;
    default:
        if (pTarget->pDynamicPath)
        {
            nY = PATH_GetYPosition(pTarget->pDynamicPath);
        }
        break;
    }

#line 82 "D2Client\\src\\Skills\\SkillsWar.cpp"
    return sub_00000001402B0180(pUnit, nSkillId, nSkillLevel, nX, nY, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
}

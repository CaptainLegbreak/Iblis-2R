// Unit/path and state/stat nomenclature follows D2MOO (MIT); layouts are build-specific.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StatListStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x74];
    short n74;                                       // +0x74
    short wAuraStat1;                                // +0x76
    unsigned char pad0078[0x28];
    short nTargetState;
    unsigned char pad00a2[0xc0];
    short wOverlay162;
};

struct D2DamageStrc
{
    unsigned char pad0000[0x18];
    int nTickCount;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_0000000140214160(unsigned char nDataSet); // 0x0000000140214160
int sub_00000001402141A0(unsigned char nDataSet); // 0x00000001402141A0
int sub_00000001402141E0(unsigned char nDataSet); // 0x00000001402141E0
void sub_00000001402F4180(unsigned char nDataSet, D2StatListStrc* pList); // 0x00000001402F4180
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pList); // 0x00000001402F7920
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bOn); // 0x00000001403354C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer); // 0x0000000140349020
int UNITS_GetDirectionToPoint(const D2UnitStrc* pUnit, int nX, int nY); // 0x0000000140349B70
unsigned char sub_00000001403AEB30(unsigned char nDirection); // 0x00000001403AEB30

// 0x0000000140524470
int sub_0000000140524470_AbsorbDamage(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pTarget, D2UnitStrc* pOther,
    D2DamageStrc* pDamage, int nSkillId)
{
#line 1086 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(pTarget);
    if (!pTarget)
        return 0;
    if (!pDamage)
    {
#line 1091 "D2Game\\src\\Skills\\SkillWar.cpp"
        D2_ASSERT(false);
        return 0;
    }

    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkill)
        return 0;

#line 1106 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(pSkill->nTargetState >= 0 && pSkill->nTargetState < sub_00000001402141A0(pGame->nDataSet));
    if (pSkill->nTargetState < 0 || pSkill->nTargetState >= sub_00000001402141A0(pGame->nDataSet))
        return 0;

    D2StatListStrc* pList = STATLIST_GetStatListFromUnitAndState(pTarget, pSkill->nTargetState);
    if (!pList)
        return 0;

    const int nGateStat = pSkill->wAuraStat1;
    if (nGateStat < 0 || nGateStat >= sub_00000001402141E0(pGame->nDataSet))
        return 0;
    if (STATLIST_GetStatValue(pGame->nDataSet, pList, nGateStat, 0) <= 0)
        return 0;

    const int nPoolStat = pSkill->n74;
    if (nPoolStat < 0 || nPoolStat >= sub_00000001402141E0(pGame->nDataSet))
        return 0;

    int nPool = STATLIST_GetStatValue(pGame->nDataSet, pList, nPoolStat, 0);
    bool bDidAbsorb = false;
    if (nPool > 0)
    {
        int nDamage = pDamage->nTickCount;
        if (nDamage > 0)
        {
            if (nPool <= nDamage)
            {
                nDamage -= nPool;
                nPool = 0;
            }
            else
            {
                nPool -= nDamage;
                nDamage = 0;
            }
            pDamage->nTickCount = nDamage;
            STATLIST_SetStatIfListIsValid(pGame->nDataSet, pList, nPoolStat, nPool, 0);
            bDidAbsorb = true;
        }
    }

    if (nPool == 0)
    {
        STATES_ToggleState(pTarget, pSkill->nTargetState, 0);
        sub_00000001402F7920_Forward(pTarget, pList);
        sub_00000001402F4180(pGame->nDataSet, pList);
    }
    else if (pOther && bDidAbsorb && pSkill->wOverlay162 >= 0 && pSkill->wOverlay162 <= sub_0000000140214160(pGame->nDataSet))
    {
        int nY;
        switch (static_cast<int>(pOther->dwUnitType))
        {
        case 2:
        case 4:
        case 5:
            nY = pOther->pStaticPath->nY;
            break;
        default:
            nY = pOther->pDynamicPath ? PATH_GetYPosition(pOther->pDynamicPath) : 0;
            break;
        }

        int nX = 0;
        switch (pOther->dwUnitType)
        {
        case 2:
        case 4:
        case 5:
            nX = pOther->pStaticPath->nX;
            break;
        default:
            if (pOther->pDynamicPath)
                nX = PATH_GetXPosition(pOther->pDynamicPath);
            break;
        }

        const auto nDirection = UNITS_GetDirectionToPoint(pTarget, nX, nY);
        const auto nOrientation = sub_00000001403AEB30(nDirection);
        UNITS_SetOverlay(pTarget, pSkill->wOverlay162 + nOrientation, 0);
    }
    return 1;
}
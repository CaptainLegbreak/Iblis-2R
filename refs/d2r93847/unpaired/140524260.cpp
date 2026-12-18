#include "D2Assert.h"

// Game record and state interfaces compared with D2MOO (MIT); the offsets are D2R-specific.
struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char pad[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    char pad[0xa2];
    short nAuraState;
};

D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
void sub_00000001402F4180(unsigned char, D2StatListStrc*); // 0x00000001402F4180
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*, int); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char, D2StatListStrc*, int, unsigned short); // 0x00000001402F5DF0
void sub_00000001402F7920(D2UnitStrc*, D2StatListStrc*); // 0x00000001402F7920
int STATES_CheckState(D2UnitStrc*, int); // 0x00000001403351B0
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
void sub_0000000140436240(unsigned char, D2UnitStrc*, int, D2StatListStrc*); // 0x0000000140436240
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*, int, int); // 0x000000014048FE80
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc*); // 0x000000014048FF00

// 0x0000000140524260
void sub_0000000140524260(unsigned char nTableSet, D2UnitStrc* pCaster, int nState, D2StatListStrc* pSourceList)
{
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pCaster);
    if (!pGame)
        return;

    const int nSkill = STATLIST_GetStatValue(pGame->nTableSet, pSourceList, 0x15e, 0);
    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkill);
    if (!pSkill)
        return;

    const unsigned short nTargets = static_cast<unsigned short>(STATLIST_GetStatValue(pGame->nTableSet, pSourceList, 0x54, 0));
    for (unsigned short i = 0; i < nTargets; ++i)
    {
        const int nType = STATLIST_GetStatValue(pGame->nTableSet, pSourceList, 0x161, i);
        const int nId = STATLIST_GetStatValue(pGame->nTableSet, pSourceList, 0x162, i);
        D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, nType, nId);
        if (!pTarget || !STATES_CheckState(pTarget, pSkill->nAuraState))
            continue;

        D2StatListStrc* pList = STATLIST_GetStatListFromUnitAndState(pTarget, pSkill->nAuraState);
#line 1736 "D2Game\\src\\Skills\\SkillWar.cpp"
        D2_ASSERT(pList);
        if (!pList)
            continue;

        const int nOwnerType = STATLIST_GetStatValue(pGame->nTableSet, pList, 0x161, 0);
        const int nOwnerId = STATLIST_GetStatValue(pGame->nTableSet, pList, 0x162, 0);
#line 1742 "D2Game\\src\\Skills\\SkillWar.cpp"
        if (nOwnerType == UNITS_GetUnitType(pCaster) && nOwnerId == UNITS_GetUnitId(pCaster, __FILE__, __LINE__))
        {
            sub_00000001402F7920(pTarget, pList);
            sub_00000001402F4180(pGame->nTableSet, pList);
        }
    }

    sub_0000000140436240(nTableSet, pCaster, nState, pSourceList);
}


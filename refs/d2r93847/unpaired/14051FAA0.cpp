// State, damage flags and coordinate interfaces follow D2MOO (MIT); x64 layouts are build-specific.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StatListStrc;
struct D2WarlockDamageContext;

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
    unsigned char pad0107[0x69];
    int nGameFrame;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x70];
    unsigned int nTargetFilter;
    unsigned char pad0074[0x10];
    int nRangeCalc;
    unsigned char pad0088[0x1a];
    short nAuraState;
    unsigned char pad00a4[0xec];
    int nDamageRatioCalc;
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
};

struct D2WarlockDamagePayload
{
    D2UnitStrc* pSource;
    const D2DamageStrc* pDamage;
    int nState;
    int nCastId;
    float fDamageMultiplier;
};

using DamageFinderCallback = int (*)(D2WarlockDamageContext*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet); // 0x00000001402141A0
void sub_00000001402F4180(unsigned char nDataSet, D2StatListStrc* pList); // 0x00000001402F4180
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
void sub_00000001402F7920(D2UnitStrc* pUnit, D2StatListStrc* pList); // 0x00000001402F7920
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine); // 0x00000001404327D0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel); // 0x0000000140432C40
bool sub_0000000140449F00(const D2DamageStrc* pDamage); // 0x0000000140449F00
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId); // 0x000000014048FE80
int sub_000000014051E830(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget); // 0x000000014051E830
unsigned short sub_000000014051EDE0(unsigned char nDataSet, D2StatListStrc* pList, int nGameFrame, int nCastId); // 0x000000014051EDE0

// 0x000000014051FAA0
int sub_000000014051FAA0_ApplyLinkedDamage(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pDefender, D2UnitStrc* pAttacker,
    const D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker || !pDamage)
        return 0;

    if ((pDamage->wResultFlags & 0x21) == 1 && sub_0000000140449F00(pDamage))
    {
        const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkill || pSkill->nAuraState < 0 || pSkill->nAuraState >= sub_00000001402141A0(pGame->nDataSet))
            return 0;

        D2StatListStrc* pList = STATLIST_GetStatListFromUnitAndState(pDefender, pSkill->nAuraState);
        if (!pList)
            return 0;

        const int nCastId = GetUnitCastId(pAttacker);
        if (!sub_000000014051EDE0(pGame->nDataSet, pList, pGame->nGameFrame, nCastId))
            return 0;

        const int nOwnerType = STATLIST_GetStatValue(pGame->nDataSet, pList, 0x161, 0);
        const int nOwnerId = STATLIST_GetStatValue(pGame->nDataSet, pList, 0x162, 0);
        D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerId);
        if (!pOwner)
        {
            sub_00000001402F7920(pDefender, pList);
            sub_00000001402F4180(pGame->nDataSet, pList);
            return 0;
        }

        const int nRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkill->nRangeCalc, nSkillId, nSkillLevel);
        D2WarlockDamagePayload payload;
        payload.pSource = pAttacker;
        payload.pDamage = pDamage;
        payload.nState = pSkill->nAuraState;
        payload.nCastId = nCastId;
        payload.fDamageMultiplier = static_cast<float>(sub_00000001403B5160(pGame->nDataSet, pOwner, pSkill->nDamageRatioCalc, nSkillId, nSkillLevel)) / 100.0f;

        if (!sub_0000000140432C40(pGame, pAttacker, pSkill, nSkillId, nSkillLevel))
        {
            const unsigned int nTargetFilter = pSkill->nTargetFilter;
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
            D2_ASSERT(pDefender);
            int nY;
            switch (static_cast<int>(pDefender->dwUnitType))
            {
            case 2:
            case 4:
            case 5:
                nY = pDefender->pStaticPath->nY;
                break;
            default:
                nY = pDefender->pDynamicPath ? PATH_GetYPosition(pDefender->pDynamicPath) : 0;
                break;
            }

            int nX;
            switch (pDefender->dwUnitType)
            {
            case 2:
            case 4:
            case 5:
                nX = pDefender->pStaticPath->nX;
                break;
            default:
                nX = pDefender->pDynamicPath ? PATH_GetXPosition(pDefender->pDynamicPath) : 0;
                break;
            }
#line 2214 "D2Game\\src\\Skills\\SkillWar.cpp"
            SKILLS_IterateAuraTargets(pGame, pOwner, nX, nY, nRange, nTargetFilter, sub_000000014051E830, &payload, 0, __FILE__, __LINE__);
        }
    }
    return 1;
}

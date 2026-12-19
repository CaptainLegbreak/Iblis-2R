#include "D2Assert.h"
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
struct StatRecord;struct Record_1400F94C0;struct Object_1402019A0;struct Record_1401B7560;
struct D2StatListStrc{char unknown[8];int ownerType,ownerGUID;};
struct D2UnitStrc{unsigned type;int classId;char u8[4];int mode;char u10[0x88-0x10];D2StatListStrc*stats;char u90[0x124-0x90];unsigned flags,flagsEx;int context;char u130[0x1BD-0x130];unsigned char version;};
struct D2GameStrc{char unknown[0x106];unsigned char nDataSet;};
struct D2SkillsTxt{char unknown[0xA2];short wAuraTargetState;char unknownA4[0x162-0xA4];short wOverlay162;char unknown164[0x190-0x164];int dwCalc[4];};
struct D2DamageStrc{char unknown[0x18];int nTickCount;};
struct Tables{char unknown[0x2D0];int stateCount;char unknown2D4[0x1268-0x2D4];int overlayCount;};
struct Slot{Tables*tables;void*unused;};extern Slot g_tables[4]; // 0x1401E14C40
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_tables[v].tables->stateCount;}
inline int OverlayCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_tables[v].tables->overlayCount;}
inline int UNITS_GetUnitType(D2UnitStrc*u){return u?u->type:6;}
// Actual SUnit.cpp IsDead body; D2R adds the flagsEx death predicate for other unit types.
inline int SUNIT_IsDead(D2UnitStrc*u){if(!u)return 1;if(u->flags&0x10000)return 1;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
Record_1401B7560* GetSkills(unsigned char,int); // 0x14006CD90
inline const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char v,int id){return reinterpret_cast<const D2SkillsTxt*>(GetSkills(v,id));}
int STATES_CheckState(D2UnitStrc*,int); // 0x14029D380
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc*,int); // 0x140254A60
// iblis: differs physical stat-list prefix view, actual state-list object returned by canonical Entry_140254A60* definition.
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs ordinary game/unit source prefixes denote canonical Game/Unit objects.
int Formula(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
inline int Evaluate(unsigned char v,D2UnitStrc*u,int calc,int id,int level){return Formula(v,reinterpret_cast<Object_1402019A0*>(u),calc,id,level);}
Record_1400F94C0* StatCost(unsigned char,int); // 0x1400F94C0
int FullStat(D2StatListStrc*,int,StatRecord*); // 0x140250F10
// iblis: differs actual StatList prefix view, canonical opaque StatList* same object.
inline int GetTotal(unsigned char v,D2StatListStrc*s,int stat,unsigned short layer){if(!s)return 0;auto record=StatCost(v,stat);if(!record)return 0;return FullStat(s,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;return GetTotal(u->version,u->stats,stat,layer);}
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc*); // 0x140256210
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x140254410
// iblis: differs actual submitted254410 establishes fourth ushort; older majority int declarations weak.
void UNITS_SetOverlay(void*,int); // 0x140281300
// Full primary SkillNec.cpp2453 LifeTap plus supported verified9384714055BCD0; callback ordinal5 independently corroborated by whole current flow.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }

    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x0000000140460F40
int SKILLS_EventFunc05_LifeTap(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker || !pUnit)
    {
        return 0;
    }

    if (UNITS_GetUnitType(pAttacker) != 0 && UNITS_GetUnitType(pAttacker) != 1)
    {
        return 0;
    }

    if ((UNITS_GetUnitType(pUnit) != 0 && UNITS_GetUnitType(pUnit) != 1) || SUNIT_IsDead(pUnit) || !pDamage || pDamage->nTickCount <= 0)
    {
        return 0;
    }

    int nLevel = nSkillLevel;
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }


    if (nSkillLevel < 0)
    {
        nLevel = 1;
    }

    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= StateCount(pGame->nDataSet) || !STATES_CheckState(pAttacker, pSkillsTxtRecord->wAuraTargetState))
    {
        return 0;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pAttacker, pSkillsTxtRecord->wAuraTargetState);
    if (!pStatList)
    {
        return 0;
    }

    const int nOwnerGUID = pStatList->ownerGUID;
    const int nOwnerType = pStatList->ownerType;
    D2UnitStrc* pOwner = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerGUID);
    const int nPercent = Evaluate(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], nSkillId, nLevel);
    const int nLifeGain = DATATBLS_ApplyRatio(pDamage->nTickCount, nPercent, 100);
    int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    if (nLife <= 0 || nMaxLife <= 0)
    {
        return 0;
    }

    nLife += nLifeGain;
    nLife = D2_MIN(nLife < 1 ? 1 : nLife, nMaxLife);
    STATLIST_SetUnitStat(pUnit, 6, nLife, 0);
    if (pSkillsTxtRecord->wOverlay162 > 0 && pSkillsTxtRecord->wOverlay162 < OverlayCount(pGame->nDataSet))
    {
        UNITS_SetOverlay(pUnit,pSkillsTxtRecord->wOverlay162);
    }

    return 1;
}

// iblis: std:c++17
// Iblis-Codex: UNITMODE_IsTargetInRange (Source/D2Client/UNIT/UnitMode.cpp), with PLAYER_IsInAuraRange inlined.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct Object_1402019A0;
struct SkillRecord
{
    short id;                              // 0x00
    char aPad02[0x4C];
    short nSrvDoFunc;                       // 0x4E
    char aPad50[0x34];
    int nAuraRangeCalc;                     // 0x84
};
struct D2SkillStrc
{
    SkillRecord* pSkillsTxt;                   // 0x00
    char aPad08[0x30];
    int nLevel;                             // 0x38
    char aPad3C[8];
    int nOwnerId;                           // 0x44
};
struct SkillList
{
    void* pUnk00;                           // 0x00
    D2SkillStrc* pLeft;                     // 0x08
    D2SkillStrc* pRight;                    // 0x10
};
struct Unit
{
    int nType;                              // 0x000
    char aPad004[0xFC];
    SkillList* pPath;                     // 0x100
    char aPad108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char aPad0000[0x1500];
    const void* pLimit_1500;                // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

Unit* sub_0000000140073B10(int id);   // 0x0000000140073B10
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
int sub_00000001402CACE0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CACE0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x0000000140283410
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_00000001402838E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402838E0
int sub_00000001402845F0(D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x00000001402845F0

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }
inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline D2SkillStrc* UNITS_GetLeftSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pPath->pLeft;
}
inline D2SkillStrc* UNITS_GetRightSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pPath->pRight;
}
inline int SKILLS_GetRawLevel(Unit* pUnit, D2SkillStrc* pSkill)
{
    int nLevel = pSkill->nLevel;
    if (pSkill->nOwnerId == -1)
        nLevel += sub_0000000140292180(Cast(pUnit), pSkill, 0);
    return nLevel;
}
inline int PLAYER_IsInAuraRange(D2SkillStrc* pSkill, Unit* pTarget)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer && pTarget)
    {
        SkillRecord* pSkillsTxt = pSkill->pSkillsTxt;
        if (pSkillsTxt)
        {
            int nLevel = SKILLS_GetRawLevel(pPlayer, pSkill);
            const unsigned char nVersion = pPlayer->nVersion;
            nLevel = SKILLS_CapSkillLevel(nLevel, GetDataTables(nVersion));
            const int nRange = sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pPlayer), pSkillsTxt->nAuraRangeCalc, pSkillsTxt->id, nLevel);
            if (UNITS_GetDistanceToOtherUnit(Cast(pPlayer), Cast(pTarget)) <= nRange)
                return 0;
        }
    }
    return 1;
}

inline int UNITS_IsOutOfReach(Unit* pPlayer, Unit* pUnit)
{
    if (sub_00000001402845F0(Cast(pPlayer), Cast(pUnit)) && !UNITS_TestCollisionBetweenInteractingUnits(Cast(pPlayer), Cast(pUnit), 0x804))
        return 0;
    return 1;
}
// Is the unit out of reach for this action of the player?
// 0x00000001400CCF60
int sub_00000001400CCF60(Unit* pSlot, Unit* pUnit, int nAction)
{
    // non-original: the skill shares the player parameter's stack slot, which gives the original's registers.
    Unit* const pPlayer = reinterpret_cast<Unit*>(pSlot);
    D2SkillStrc*& pSkill = reinterpret_cast<D2SkillStrc*&>(pSlot);
    switch (nAction)
    {
    case 6:
        pSkill = UNITS_GetLeftSkill(pPlayer);
        break;
    case 13:
        pSkill = UNITS_GetRightSkill(pPlayer);
        break;
    default:
        pSkill = nullptr;
        break;
    }

    SkillRecord* pSkillsTxt;
    if (pSkill && (pSkillsTxt = pSkill->pSkillsTxt) != nullptr && pSkillsTxt->nSrvDoFunc == 19)
    {
        if (!PLAYER_IsInAuraRange(pSkill, pUnit))
            return 0;
        return 1;
    }
    if (pUnit)
    {
        if (pUnit->nType == 2)
        {
            return UNITS_IsOutOfReach(pPlayer, pUnit);
        }
        if (pUnit->nType == 4 || pUnit->nType == 5)
        {
            return sub_00000001402CACE0(Cast(pUnit), Cast(pPlayer)) > 4;
        }
    }
    if (sub_0000000140283680(Cast(pPlayer), Cast(pUnit), sub_00000001402838E0(Cast(pPlayer), Cast(pUnit)), nullptr))
        return 0;
    return 1;
}

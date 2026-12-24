// iblis: std:c++17
// Iblis-Codex: UNITMODE_IsTargetInRange (Source/D2Client/UNIT/UnitMode.cpp), with PLAYER_IsInAuraRange inlined.
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct Object_1401B5340;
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
    char aPad08[0x38];
    int nLevel;                             // 0x40
    char aPad3C[8];
    int nOwnerGUID;                           // 0x4C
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
    char aPad0000[0x14E0];
    const void* pLimit_1500;                // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;   // 0x0000000141DD2314

Unit* sub_000000014006B290(int id);   // 0x000000014006B290
int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int UNITS_TestCollisionBetweenInteractingUnits(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int sub_000000014023C940(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014023C940
int sub_000000014023D600(D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x000000014023D600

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
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_000000014024B130(Cast(pUnit), pSkill, 0);
    return nLevel;
}
inline int PLAYER_IsInAuraRange(D2SkillStrc* pSkill, Unit* pTarget)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer && pTarget)
    {
        SkillRecord* pSkillsTxt = pSkill->pSkillsTxt;
        if (pSkillsTxt)
        {
            int nLevel = SKILLS_GetRawLevel(pPlayer, pSkill);
            const unsigned char nVersion = pPlayer->nVersion;
            nLevel = SKILLS_CapSkillLevel(nLevel, GetDataTables(nVersion));
            const int nRange = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pPlayer), pSkillsTxt->nAuraRangeCalc, pSkillsTxt->id, nLevel);
            if (UNITS_GetDistanceToOtherUnit(Cast(pPlayer), Cast(pTarget)) <= nRange)
                return 0;
        }
    }
    return 1;
}

inline int UNITS_IsOutOfReach(Unit* pPlayer, Unit* pUnit)
{
    if (sub_000000014023D600(Cast(pPlayer), Cast(pUnit)) && !UNITS_TestCollisionBetweenInteractingUnits(Cast(pPlayer), Cast(pUnit), 0x804))
        return 0;
    return 1;
}
// Is the unit out of reach for this action of the player?
// 0x00000001400B5A30
int sub_00000001400B5A30(Unit* pSlot, Unit* pUnit, int nAction)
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
            return sub_00000001402817F0(Cast(pUnit), Cast(pPlayer)) > 4;
        }
    }
    if (UNITS_IsInMeleeRange(Cast(pPlayer), Cast(pUnit), sub_000000014023C940(Cast(pPlayer), Cast(pUnit)), nullptr))
        return 0;
    return 1;
}

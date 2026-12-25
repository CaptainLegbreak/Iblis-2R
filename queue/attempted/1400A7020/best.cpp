#include "D2Assert.h"

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct StatList;
struct StatRecord;
struct Skill_1400A7020
{
    const short* pSkillsTxt;                // 0x00: its first word is the skill's id
    char pad008[0x4C - 0x08];
    int nOwnerId;                           // 0x4C
};
struct SkillList_1400A7020
{
    void* p00;                              // 0x00
    Skill_1400A7020* pLeftSkill;            // 0x08
    Skill_1400A7020* pRightSkill;           // 0x10
};
struct Unit
{
    char pad000[0x88];
    StatList* stats;                        // 0x088
    char pad090[0x100 - 0x90];
    SkillList_1400A7020* pSkills;           // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

// What the interface shows of a unit.
struct UnitState_1400A7020
{
    int nLife;                              // 0x00
    int nMaxLife;                           // 0x04
    int nMana;                              // 0x08
    int nMaxMana;                           // 0x0C
    int nStamina;                           // 0x10
    int nMaxStamina;                        // 0x14
    int nRightSkill;                        // 0x18
    int nLeftSkill;                         // 0x1C
    int nRightSkillOwner;                   // 0x20
    int nLeftSkillOwner;                    // 0x24
};

inline int STATLIST_GetListStat(StatList* pStats, unsigned char nVersion, int nStat, unsigned short nLayer)
{
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
inline int STATLIST_GetListStat2(Unit* pUnit, int& nTo, int nValue, int nStat)
{
    if (!pUnit)
    {
        nTo = nValue;
        return 0;
    }
    StatList* pStats = pUnit->stats;
    nTo = nValue;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, pRecord);
}
inline int STATLIST_GetUnitStat(Unit* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats; pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}
inline Skill_1400A7020* UNITS_GetLeftSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeftSkill;
}
inline Skill_1400A7020* UNITS_GetRightSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}

inline int SKILL_GetId(const Skill_1400A7020* pSkill)
{
    return pSkill ? *pSkill->pSkillsTxt : 0;
}
inline int SKILL_GetOwner(const Skill_1400A7020* pSkill)
{
    return pSkill ? pSkill->nOwnerId : -1;
}

__forceinline void SetStatDirect(int* pTo, Unit* pUnit, int nStat)
{
    StatList* pStats; StatRecord* pRecord;
    if (!pUnit || !(pStats = pUnit->stats) || !(pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat)))
        *pTo = 0;
    else
        *pTo = sub_000000014020BB70(pStats, nStat << 16, pRecord);
}
__forceinline void SetTwo(int* pFirst, int nFirst, int* pTo, Unit* pUnit, int nStat)
{
    if (!pUnit)
    {
        *pFirst = nFirst;
        *pTo = 0;
            VanishingLoop(1);
        return;
    }
    StatList* pStats = pUnit->stats;
    *pFirst = nFirst;
    if (!pStats)
    {
        *pTo = 0;
        return;
    }
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
    {
        *pTo = 0;
        return;
    }
    *pTo = sub_000000014020BB70(pStats, nStat << 16, pRecord);
}
__forceinline void SetStat(int& nTo, Unit* pUnit, int nStat) { nTo = STATLIST_GetUnitStat(pUnit, nStat, 0); }
inline int UNITS_GetStat6(Unit* pUnit) { return STATLIST_GetUnitStat(pUnit, 6, 0); }
inline int UNITS_GetStat8(Unit* pUnit) { return STATLIST_GetUnitStat(pUnit, 8, 0); }
inline int UNITS_GetStat10(Unit* pUnit) { return STATLIST_GetUnitStat(pUnit, 10, 0); }

__forceinline void SetStamina(UnitState_1400A7020* pState, Unit* pUnit)
{
    if (!pUnit)
    {
        pState->nStamina = 0;
        return;
    }
    StatList* pStats = pUnit->stats;
    if (!pStats)
    {
        pState->nStamina = 0;
        return;
    }
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, 10);
    if (!pRecord)
    {
        pState->nStamina = 0;
        return;
    }
    pState->nStamina = sub_000000014020BB70(pStats, 10 << 16, pRecord);
}
__forceinline void SetStatRef(int& nTo, Unit* pUnit, int nStat)
{
    if (!pUnit)
    {
        nTo = 0;
        return;
    }
    StatList* pStats = pUnit->stats;
    if (!pStats)
    {
        nTo = 0;
        return;
    }
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
    {
        nTo = 0;
        return;
    }
    nTo = sub_000000014020BB70(pStats, nStat << 16, pRecord);
}

// Takes down a unit's life, mana and stamina and its two chosen skills.
// 0x00000001400A7020
void sub_00000001400A7020(Unit* pUnit, UnitState_1400A7020* pState)
{ UnitState_1400A7020* c_pState = pState; UnitState_1400A7020*& l_pState = c_pState;
    const int nLife = STATLIST_GetUnitStat(pUnit, 6, 0);
    SetTwo(&l_pState->nLife, nLife, &l_pState->nMana, pUnit, 8);
    SetTwo(&l_pState->nLife, l_pState->nLife, &l_pState->nStamina, pUnit, 10);
    const Skill_1400A7020* pLeft = UNITS_GetLeftSkill(pUnit);
    const int nLeftId = SKILL_GetId(pLeft);
    l_pState->nLeftSkillOwner = SKILL_GetOwner(pLeft);
    l_pState->nLeftSkill = nLeftId;
    struct W_pRight_14 { const Skill_1400A7020* v; }; W_pRight_14 w_pRight; w_pRight.v = UNITS_GetRightSkill(pUnit); const Skill_1400A7020*& pRight = w_pRight.v;
    l_pState->nRightSkillOwner = SKILL_GetOwner(pRight);
    l_pState->nRightSkill = SKILL_GetId(pRight);
}

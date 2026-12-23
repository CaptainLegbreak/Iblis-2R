// iblis: std:c++17
// Iblis-Codex: SKILLS_StartSkillOnUnit (Source/D2Client/SKILLS/Skills.cpp), with the dual wield swap inlined.
#include "D2Assert.h"

struct D2UnitStrc;
struct SkillRecord
{
    short nId;                              // 0x00
};
struct D2SkillStrc
{
    SkillRecord* pRecord;                   // 0x00
    D2SkillStrc* pNext;                     // 0x08
    char aPad10[0x20];
    int nFlags;                             // 0x30
    char aPad34[0x10];
    int nOwnerId;                           // 0x44
};
struct SkillList
{
    D2SkillStrc* pFirst;                    // 0x00
    char aPad08[0x10];
    D2SkillStrc* pCurrent;                  // 0x18
};
struct Unit
{
    int nType;                              // 0x000
    char aPad004[0xFC];
    SkillList* pSkills;                     // 0x100
    char aPad108[0x24];
    int nSkillUseId;                        // 0x12C
};
struct Settings_077F30
{
    char aPad00[0x68];
    int nSkillUseCounter;                   // 0x68
};
struct SkillArgs
{
    int nSkillId;                           // 0x00
    char aPad04[4];
    int nSkillLevel;                        // 0x08
    char aPad0C[4];
    int nTargetType;                        // 0x10
    char aPad14[4];
    int nTargetId;                          // 0x18
    char aPad1C[4];
    int nOwnerId;                           // 0x20
};
struct Unit_140075E70;
struct EventArgs_1400CCE90;
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_00000001402844D0(D2UnitStrc* pUnit);   // 0x00000001402844D0
D2SkillStrc* sub_00000001401BB1C0(Unit* pUnit, int nSkillId);   // 0x00000001401BB1C0
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
void sub_0000000140075E70(Unit_140075E70* pUnit, int bInitialize);   // 0x0000000140075E70
int sub_00000001401B9680(Unit* pUnit, int nSkillId, int nSkillLevel, int nOwnerId, int nUnk);   // 0x00000001401B9680
int sub_00000001400CCE90(int nEvent, D2UnitStrc* pUnit, EventArgs_1400CCE90* pArgs, int nValue, int nAltValue);   // 0x00000001400CCE90
void sub_00000001402C9820(int, int, int, unsigned, const char*, unsigned long long, const char*, ...);   // 0x00000001402C9820
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }

__forceinline int CLIENT_GetNextSkillUseId()
{
    // non-original: the pointer in a class of its own decides where it is loaded
    struct { Settings_077F30* p; } tGame = { g_0000000141E11688 };
    if (!tGame.p)
        return -1;
    const int nId = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nId;
    return nId;
}
inline D2SkillStrc* UNITS_GetCurrentSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pCurrent;
}
inline D2SkillStrc* UNITS_GetAttackSkill(Unit* pUnit)
{
    if (pUnit->pSkills)
    {
        for (D2SkillStrc* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
        {
            if (pSkill->pRecord->nId == 0 && pSkill->nOwnerId == -1)
                return pSkill;
        }
    }
    return nullptr;
}
__forceinline void UNITS_SetCurrentSkill(Unit* pUnit, D2SkillStrc* pSkill)
{
    const int nId = CLIENT_GetNextSkillUseId();
    if (pUnit->pSkills)
        pUnit->pSkills->pCurrent = pSkill;
    pUnit->nSkillUseId = nId;
}

// Starts a skill on a unit. A dual wielder's skill may be replaced for the moment by the one for the other hand.
// 0x00000001401BB3F0
int sub_00000001401BB3F0(Unit* pUnitSlot, SkillArgs* pArgsSlot)
{
    Unit* const pUnit = pUnitSlot;
    SkillArgs* const pArgs = pArgsSlot;
    // non-original: these two share the parameters' stack slots, as in the original.
    int& nOldSkill = *reinterpret_cast<int*>(&pUnitSlot);
    int& bSwapped = *reinterpret_cast<int*>(&pArgsSlot);
    int nSkill = pArgs->nSkillId;
    nOldSkill = nSkill;
    bSwapped = 0;
    int nResult = 0;
    D2SkillStrc* pCurrent = UNITS_GetCurrentSkill(pUnit);
    if (sub_00000001402844D0(Cast(pUnit)) && pUnit->nType != 1)
    {
        D2SkillStrc* const pAttack = UNITS_GetAttackSkill(pUnit);
        const int nFlags = pAttack->nFlags;
        pCurrent = sub_00000001401BB1C0(pUnit, nSkill);
        if (pCurrent)
        {
            nSkill = pCurrent->pRecord->nId;
            bSwapped = nFlags != (pAttack->pRecord->nId == 0 ? pAttack->nFlags : -1);
            UNITS_SetCurrentSkill(pUnit, pCurrent);
        }
    }

    Unit* const pTarget = sub_000000014006DD30(pArgs->nTargetId, pArgs->nTargetType);
    if (pTarget)
    {
        sub_000000014027EC60(Cast(pUnit), Cast(pTarget));
        sub_0000000140075E70(reinterpret_cast<Unit_140075E70*>(pUnit), 0);
        nResult = sub_00000001401B9680(pUnit, nSkill, pArgs->nSkillLevel, pArgs->nOwnerId, 0);
    }
    else
    {
        sub_00000001400CCE90(7, Cast(pUnit), nullptr, 0, 0);
        sub_00000001402C9820(1, 2, 4, 0x40, g_00000001415F6C40, 0, "StartsStartSkillID - Invalid Target");
    }
    if (!nResult && bSwapped)
    {
        D2SkillStrc* const pNow = UNITS_GetCurrentSkill(pUnit);
        D2SkillStrc* const pOld = sub_00000001401BB1C0(pUnit, nOldSkill);
        if (pNow && pNow == pCurrent && pNow != pOld)
            UNITS_SetCurrentSkill(pUnit, pOld);
    }
    return nResult;
}

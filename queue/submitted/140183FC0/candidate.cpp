// iblis: std:c++17
// Iblis-Codex: SKILLS_StartSkillOnUnit (Source/D2Client/SKILLS/Skills.cpp), with the dual wield swap inlined.
#include "D2Assert.h"

struct D2UnitStrc;
struct SkillRecord
{
    short id;                              // 0x00
};
struct D2SkillStrc
{
    SkillRecord* pSkillsTxt;                   // 0x00
    D2SkillStrc* pNext;                     // 0x08
    char aPad10[0x20];
    int nTargetGUID;                             // 0x30
    char aPad34[0x18];
    int nOwnerGUID;                           // 0x44
};
struct SkillList
{
    D2SkillStrc* first;                    // 0x00
    char aPad08[0x10];
    D2SkillStrc* used;                  // 0x18
};
struct Unit
{
    int nType;                              // 0x000
    char aPad004[0xFC];
    SkillList* pSkills;                     // 0x100
    char aPad108[0x24];
    int nTargetIndex;                        // 0x12C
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
    int nOwnerGUID;                           // 0x20
};
struct Unit_14006C370;
struct EventArgs_1400B5960;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
bool sub_000000014023D4E0(D2UnitStrc* pUnit);   // 0x000000014023D4E0
// iblis: differs the same object under the type this unit uses
D2SkillStrc* SKILLS_SwapDualWieldSkill(Unit* pUnit, int nSkillId);   // 0x0000000140183D60
// iblis: differs the same object under the type this unit uses
struct UnitHashTable_140067470 { Unit* apFirst[128]; };
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the same object under the type this unit uses
inline Unit* CLIENT_GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void sub_0000000140237D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140237D10
// iblis: differs the same object under the type this unit uses
void sub_000000014006C370(Unit_14006C370* pUnit, int bInitialize);   // 0x000000014006C370
int SKILLS_StartClientSkill(Unit* pUnit, int nSkillId, int nSkillLevel, int nOwnerGUID, int nUnk);   // 0x00000001401821F0
int sub_00000001400B5960(int nEvent, D2UnitStrc* pUnit, EventArgs_1400B5960* pArgs, int nValue, int nAltValue);   // 0x00000001400B5960
void sub_0000000140280340(int, int, int, unsigned, const char*, unsigned long long, const char*, ...);   // 0x0000000140280340
// iblis: differs the same object under the type this unit uses
extern const char g_debug[];   // 0x0000000141568C30

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }

// non-original: the pointer in a class of its own decides where it is loaded
inline unsigned int CLIENT_GetNextSkillUseId()
{
    struct
    {
        Settings_077F30* p;
    } tGame;
    tGame.p = g_0000000141D22448;
    if (!tGame.p)
        return 0xFFFFFFFF;
    const int nCastId = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nCastId;
    return nCastId;
}
inline D2SkillStrc* UNITS_GetCurrentSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->used;
}
inline D2SkillStrc* SKILLLIST_GetSkill(SkillList* pSkills, int nSkillId, unsigned int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pSkills->first;
    if (!pSkill)
        return nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->id == nSkillId && (unsigned int)pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
        pSkill = pSkill->pNext;
    }
    return nullptr;
}
inline D2SkillStrc* UNITS_GetAttackSkill(Unit* pUnit)
{
    
    return SKILLLIST_GetSkill(pUnit->pSkills, 0, -1);
}
__forceinline void UNITS_SetCurrentSkill(Unit* pUnit, D2SkillStrc* pSkill)
{
    const int id = CLIENT_GetNextSkillUseId();
    if (pUnit->pSkills)
        pUnit->pSkills->used = pSkill;
    pUnit->nTargetIndex = id;
}

// Starts a skill on a unit. A dual wielder's skill may be replaced for the moment by the one for the other hand.
// 0x0000000140183FC0
int sub_0000000140183FC0(Unit* pUnit, SkillArgs* pArgs)
{
    int bSwapped = 0;
    int nSkill = pArgs->nSkillId;
    const int nOldSkill = nSkill;
    D2SkillStrc* used = UNITS_GetCurrentSkill(pUnit);
    int nResult = 0;
    if (sub_000000014023D4E0(Cast(pUnit)) && pUnit->nType != 1)
    {
        D2SkillStrc* const pAttack = UNITS_GetAttackSkill(pUnit);
        const int nTargetGUID = pAttack->nTargetGUID;
        used = SKILLS_SwapDualWieldSkill(pUnit, nSkill);
        if (used)
        {
            nSkill = used->pSkillsTxt->id;
            bSwapped = nTargetGUID != (pAttack->pSkillsTxt->id == 0 ? pAttack->nTargetGUID : -1);
            UNITS_SetCurrentSkill(pUnit, used);
        }
    }

    Unit* const pTarget = CLIENT_GetUnit(pArgs->nTargetId, pArgs->nTargetType);
    if (pTarget)
    {
        sub_0000000140237D10(Cast(pUnit), Cast(pTarget));
        sub_000000014006C370(reinterpret_cast<Unit_14006C370*>(pUnit), 0);
        nResult = SKILLS_StartClientSkill(pUnit, nSkill, pArgs->nSkillLevel, pArgs->nOwnerGUID, 0);
    }
    else
    {
        sub_00000001400B5960(7, Cast(pUnit), nullptr, 0, 0);
        sub_0000000140280340(1, 2, 4, 0x40, g_debug, 0, "StartsStartSkillID - Invalid Target");
    }
    if (!nResult && bSwapped)
    {
        D2SkillStrc* const pNow = UNITS_GetCurrentSkill(pUnit);
        D2SkillStrc* const pOld = SKILLS_SwapDualWieldSkill(pUnit, nOldSkill);
        if (pNow && pNow == used && pNow != pOld)
            UNITS_SetCurrentSkill(pUnit, pOld);
    }
    return nResult;
}

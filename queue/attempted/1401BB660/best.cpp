// Iblis-Codex: SKILLS_StartSkillAtPos (Source/D2Client/SKILLS/Skills.cpp), with the dual wield swap inlined.
#include "D2Assert.h"

struct D2UnitStrc;
struct Unit;
struct MonsterRecord
{
    char aPad00[0x44];
    unsigned int dwCode;                    // 0x44
};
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
struct Path
{
    char aPad00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char aPad14[0x5C];
    Unit* pTargetUnit;                      // 0x70
    char aPad78[0xC];
    float fDirection;                       // 0x84
};
struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[0x30];
    Path* pPath;                            // 0x038
    char aPad040[0xC0];
    SkillList* pSkills;                     // 0x100
    char aPad108[0x24];
    int nSkillUseId;                        // 0x12C
    char aPad130[0x8D];
    unsigned char nVersion;                 // 0x1BD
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
    int nX;                                 // 0x10
    char aPad14[4];
    int nY;                                 // 0x18
    char aPad1C[4];
    int nOwnerId;                           // 0x20
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_00000001402844D0(D2UnitStrc* pUnit);   // 0x00000001402844D0
D2SkillStrc* sub_00000001401BB1C0(Unit* pUnit, int nSkillId);   // 0x00000001401BB1C0
void sub_0000000140280E80(Unit* pUnit, int nX, int nY);   // 0x0000000140280E80
MonsterRecord* sub_000000014006CAE0(unsigned char nVersion, int nClassId);   // 0x000000014006CAE0
void sub_000000014026C0B0(Path* pPath, float fDirection);   // 0x000000014026C0B0
int sub_00000001401B9680(Unit* pUnit, int nSkillId, int nSkillLevel, int nOwnerId, int nUnk);   // 0x00000001401B9680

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

inline void PATH_SetTargetPos(Unit* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit->nType != 5);
    Path* const pPath = pUnit->pPath;
    if (pPath)
    {
        pPath->nTargetX = (unsigned short)nX;
        pPath->nTargetY = (unsigned short)nY;
        pPath->pTargetUnit = nullptr;
    }
}
inline unsigned char PATH_GetNewDirection(Unit* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    if (!pUnit->pPath)
        return 0;
    return (unsigned char)(int)pUnit->pPath->fDirection;
}
inline void UNITS_SetTargetUnitForDynamicUnit(Unit* pUnit, Unit* pTarget)
{
    if (pUnit->nType == 0 || pUnit->nType == 1 || pUnit->nType == 3)
    {
        pUnit->pPath->pTargetUnit = pTarget;
        return;
    }
    D2_ASSERT(false);
}

// Starts a skill at a place. A dual wielder's skill may be replaced for the moment by the one for the other hand.
// 0x00000001401BB660
int sub_00000001401BB660(Unit* pUnit, SkillArgs* pArgs)
{
    const int nY = pArgs->nY;
    int nSkill = pArgs->nSkillId;
    const int nX = pArgs->nX;
    const int nOldSkill = nSkill;
    int bSwapped = 0;
    D2SkillStrc* pCurrent = UNITS_GetCurrentSkill(pUnit);
    const unsigned char nVersion = pUnit->nVersion;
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

    PATH_SetTargetPos(pUnit, nX, nY);
    sub_0000000140280E80(pUnit, nX, nY);
    if (pUnit->nType == 1)
    {
        MonsterRecord* const pRecord = sub_000000014006CAE0(nVersion, pUnit->nClassId);
        if (pRecord && pRecord->dwCode == 0x20204250)
        {
            unsigned char nDirection = PATH_GetNewDirection(pUnit);
            nDirection -= 8;
            nDirection &= 0x3F;
            sub_000000014026C0B0(pUnit->pPath, (float)nDirection);
        }
    }

    UNITS_SetTargetUnitForDynamicUnit(pUnit, nullptr);
    const int nResult = sub_00000001401B9680(pUnit, nSkill, pArgs->nSkillLevel, pArgs->nOwnerId, 0);
    if (!nResult && bSwapped)
    {
        D2SkillStrc* const pNow = UNITS_GetCurrentSkill(pUnit);
        D2SkillStrc* const pOld = sub_00000001401BB1C0(pUnit, nOldSkill);
        if (pNow && pNow == pCurrent && pNow != pOld)
            UNITS_SetCurrentSkill(pUnit, pOld);
    }
    return nResult;
}

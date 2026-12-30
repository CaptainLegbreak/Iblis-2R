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
struct Path
{
    char aPad00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char aPad14[0x5C];
    Unit* target;                      // 0x70
    char aPad78[0xC];
    float newDirection;                       // 0x84
};
struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[0x30];
    Path* pDynamicPath;                            // 0x038
    char aPad040[0xC0];
    SkillList* pSkills;                     // 0x100
    char aPad108[0x24];
    int nTargetIndex;                        // 0x12C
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
    int nOwnerGUID;                           // 0x20
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
bool sub_000000014023D4E0(D2UnitStrc* pUnit);   // 0x000000014023D4E0
// iblis: differs the same object under the type this unit uses
D2SkillStrc* SKILLS_SwapDualWieldSkill(Unit* pUnit, int nSkillId);   // 0x0000000140183D60
// iblis: differs the same object under the type this unit uses
void sub_0000000140239EE0(Unit* pUnit, int nX, int nY);   // 0x0000000140239EE0
// iblis: differs the same object under the type this unit uses
MonsterRecord* sub_00000001400670E0(unsigned char nVersion, int nClassId);   // 0x00000001400670E0
void sub_0000000140225230(Path* pPath, float fDirection);   // 0x0000000140225230
// iblis: differs the same object under the type this unit uses
int SKILLS_StartClientSkill(Unit* pUnit, int nSkillId, int nSkillLevel, int nOwnerGUID, int nUnk);   // 0x00000001401821F0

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

__forceinline void PATH_SetTargetPos(Unit* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit->nType != 5);
    Path* const pPath = pUnit->pDynamicPath;
    if (pPath)
    {
        pPath->nTargetX = (unsigned short)nX;
        pPath->nTargetY = (unsigned short)nY;
        pPath->target = nullptr;
    }
}
inline unsigned char PATH_GetNewDirection(Unit* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    if (!pUnit->pDynamicPath)
        return 0;
    return (unsigned char)pUnit->pDynamicPath->newDirection;
}
inline void PATH_SetNewDirection(Unit* pUnit, unsigned char nDirection)
{
    sub_0000000140225230(pUnit->pDynamicPath, (float)nDirection);
}
inline void UNITS_SetTargetUnitForDynamicUnit(Unit* pUnit, Unit* pTarget)
{
    if (pUnit->nType == 0 || pUnit->nType == 1 || pUnit->nType == 3)
    {
        pUnit->pDynamicPath->target = pTarget;
        return;
    }
    D2_ASSERT(false);
}

// Starts a skill at a place. A dual wielder's skill may be replaced for the moment by the one for the other hand.
// 0x0000000140184240
int sub_0000000140184240(Unit* pUnit, SkillArgs* pArgs)
{
    const int nX = pArgs->nX;
    const int nY = pArgs->nY;
    int nSkill = pArgs->nSkillId;
    const int nOldSkill = nSkill;
    int bSwapped = 0;
    D2SkillStrc* used = UNITS_GetCurrentSkill(pUnit);
    const unsigned char nVersion = pUnit->nVersion;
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

    PATH_SetTargetPos(pUnit, nX, nY);
    sub_0000000140239EE0(pUnit, nX, nY);
    if (pUnit->nType == 1)
    {
        MonsterRecord* const pSkillsTxt = sub_00000001400670E0(nVersion, pUnit->nClassId);
        if (pSkillsTxt && pSkillsTxt->dwCode == 0x20204250)
        {
            unsigned char nDirection = PATH_GetNewDirection(pUnit);
            nDirection -= 8;
            nDirection &= 0x3F;
            sub_0000000140225230(pUnit->pDynamicPath, (float)nDirection);
        }
    }

    UNITS_SetTargetUnitForDynamicUnit(pUnit, nullptr);
    const int nResult = SKILLS_StartClientSkill(pUnit, nSkill, pArgs->nSkillLevel, pArgs->nOwnerGUID, 0);
    if (!nResult && bSwapped)
    {
        D2SkillStrc* const pNow = UNITS_GetCurrentSkill(pUnit);
        D2SkillStrc* const pOld = SKILLS_SwapDualWieldSkill(pUnit, nOldSkill);
        if (pNow && pNow == used && pNow != pOld)
            UNITS_SetCurrentSkill(pUnit, pOld);
    }
    return nResult;
}

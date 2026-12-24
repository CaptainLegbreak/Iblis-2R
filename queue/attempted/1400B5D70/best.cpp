// Iblis-Codex: UNITMODE_TryMonsterAction (Source/D2Client/UNIT/UnitMode.cpp).
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                             // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                    // 0x00
    D2SkillStrc* pNextSkill;                    // 0x08
    char unk0x10[0x44 - 0x10];
    int nOwnerGUID;                             // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;                   // 0x00
    D2SkillStrc* pLeftSkill;                    // 0x08
    D2SkillStrc* pRightSkill;                   // 0x10
};
struct Unit
{
    int nType;                                  // 0x00
    char unk0x04[0x0C - 0x04];
    int nMode;                                  // 0x0C
    char unk0x10[0x100 - 0x10];
    D2SkillListStrc* pSkills;                   // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int nFlags;                        // 0x124
    unsigned int nFlagsEx;                      // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nVersion;                     // 0x1BD
};
struct Record_1401B7560
{
    char unk0x00[0x27];
    unsigned char nFlags27;                     // 0x27
};
struct sub_000000014002F440_Element
{
    bool bEnabled;                              // 0x00
    bool bRefresh;                              // 0x01
    char unk0x02[0x10 - 0x02];
};
extern sub_000000014002F440_Element g_0000000141D22FE0[];   // 0x0000000141D22FE0
extern int g_PlayerIndex;   // 0x0000000141DD2314

int sub_00000001400B5A30(Unit* pPlayer, Unit* pUnit, int nAction);   // 0x00000001400B5A30
void sub_00000001400B5C60(Unit* pPlayer, int nAction, int nArg1, int nArg2);   // 0x00000001400B5C60
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390

inline D2SkillStrc* UNITS_GetLeftSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeftSkill;
}
inline D2SkillStrc* UNITS_GetRightSkill(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}
inline D2SkillStrc* SKILLS_GetSkillById(Unit* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills) return nullptr; for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill) { if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID) return pSkill; }
    return nullptr;
}

__forceinline bool CUNIT_IsDeadOrDying(Unit* pUnit)
{
    if (!pUnit || (pUnit->nFlags & 0x10000))
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->nMode == 0 || pUnit->nMode == 17;
    case 1:
        return pUnit->nMode == 0 || pUnit->nMode == 12;
    default:
        if (pUnit->nFlagsEx & 0x4000000)
            return true;
        return false;
    }
}


inline D2SkillStrc* UNITMODE_GetActionSkill(Unit* pPlayer, int nAction)
{
    switch (nAction) {case 5: case 6: case 7: case 8: case 9: case 10: return UNITS_GetLeftSkill(pPlayer);case 12: case 13: case 14: case 15: case 16: case 17: return UNITS_GetRightSkill(pPlayer);case 11: case 18: case 45: return SKILLS_GetSkillById(pPlayer, 0, -1);default: return nullptr;}
}
inline bool UNITMODE_IsCorpseSkill(unsigned char nVersion, D2SkillStrc* pSkill)
{
    if (!pSkill) return false;
    Record_1401B7560* pTxt = sub_0000000140067390(nVersion, pSkill->pSkillsTxt->nSkillId);
    return pTxt && (pTxt->nFlags27 & 1);
}
inline int UNITMODE_CanTarget(unsigned char nVersion, Unit* pPlayer, Unit* pUnit, int nAction)
{
    if (CUNIT_IsDeadOrDying(pUnit)) return UNITMODE_IsCorpseSkill(nVersion, UNITMODE_GetActionSkill(pPlayer, nAction));
    return pUnit->nFlags & 2;
}

inline void SELECT_RefreshHoverUnit(unsigned int nPlayer)
{
    g_0000000141D22FE0[nPlayer].bRefresh = true;
    sub_00000001400E98D0(nPlayer);
}

// Tries an action of the player on a monster: 1 when the monster is out of reach.
// 0x00000001400B5D70
int sub_00000001400B5D70(Unit* pPlayer, Unit* pUnit, int nAction, int nArg1, int nArg2)
{
    const unsigned int nPlayer = g_PlayerIndex;
    const unsigned char nVersion = !pPlayer ? 0 : pPlayer->nVersion;
    if (CUNIT_IsDeadOrDying(pUnit))
    {
        D2SkillStrc* pSkill = UNITMODE_GetActionSkill(pPlayer, nAction);
        if (!UNITMODE_IsCorpseSkill(nVersion, pSkill)) { SELECT_RefreshHoverUnit(nPlayer); return 0; }
}
    else if (!(pUnit->nFlags & 2)) { SELECT_RefreshHoverUnit(nPlayer); return 0; }

    if (sub_00000001400B5A30(pPlayer, pUnit, nAction))
    {
        sub_00000001400B5C60(pPlayer, nAction, nArg1, nArg2);
        return 0;
    }
    return 1;
}

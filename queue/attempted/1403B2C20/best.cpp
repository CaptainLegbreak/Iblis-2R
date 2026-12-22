#include "D2Assert.h"

struct SkillTxt_1403B2C20
{
    short nSkillId;                         // 0x00
};
struct Skill_1403B2C20
{
    SkillTxt_1403B2C20* pTxt;               // 0x00
    char pad08[0x38 - 0x08];
    int nLevel;                             // 0x38
    char pad3C[0x44 - 0x3C];
    int nQuantity;                          // 0x44
};
struct Holder
{
    char pad00[0x18];
    Skill_1403B2C20* pFirst;                // 0x18
};
struct Unit
{
    int type;                               // 0x00
    char pad04[0x100 - 0x04];
    Holder* pPath;                          // 0x100
    char pad108[0x12C - 0x108];
    int n12C;                               // 0x12C
    char pad130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};
struct Game;
struct Limits_1403B2C20
{
    int nMaxLevel;                          // 0x00
};
struct Tables
{
    char before[0x1500];
    Limits_1403B2C20* pLimits;              // 0x1500
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}

int sub_0000000140292180(Unit* pUnit, Skill_1403B2C20* pSkill, int nFlags);   // 0x0000000140292180
void sub_00000001403B1DF0(Game* pGame, Unit* pUnit, int nSkillId, int nLevel, int a5, int a6, int a7);   // 0x00000001403B1DF0
void sub_00000001403B2AB0(Game* pGame, Unit* pUnit, int nSkillId, int nLevel, int a5, int a6);   // 0x00000001403B2AB0

// Applies the unit's current skill at its level (plus bonus levels when the skill has no quantity), capped to the
// maximum level.
// 0x00000001403B2C20
void sub_00000001403B2C20(Game* pGame, Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pPath)
        return;
    Skill_1403B2C20* pSkill = pUnit->pPath->pFirst;
    if (!pSkill)
        return;
    const int nSkillId = pSkill->pTxt->nSkillId;
    int nLevel = pSkill->nLevel;
    if (pSkill->nQuantity == -1)
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    Limits_1403B2C20* pLimits = GetTables(pUnit->tableIndex)->pLimits;
    int nUsed = nLevel > 0 ? nLevel : 0;
    if (nUsed >= pLimits->nMaxLevel)
        nUsed = pLimits->nMaxLevel;
    sub_00000001403B1DF0(pGame, pUnit, nSkillId, nUsed, 1, 0, 0);
    sub_00000001403B2AB0(pGame, pUnit, nSkillId, nUsed, pUnit->n12C, 0);
}

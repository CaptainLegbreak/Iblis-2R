#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct SkillTxt_140366EF0
{
    short nSkillId;                         // 0x00
};
struct Skill_140366EF0
{
    SkillTxt_140366EF0* pTxt;               // 0x00
    char pad08[0x38 - 0x08];
    int nLevel;                             // 0x38
    char pad3C[0x44 - 0x3C];
    int nQuantity;                          // 0x44
};
struct Holder
{
    char pad00[0x18];
    Skill_140366EF0* pFirst;                // 0x18
};
struct Unit
{
    int type;                               // 0x00
    char pad04[0x100 - 0x04];
    Holder* pPath;                          // 0x100
    char pad108[0x12C - 0x108];
    int nTargetIndex;                               // 0x12C
    char pad130[0x1BD - 0x130];
    unsigned char tableIndex;               // 0x1BD
};
struct Game;
struct Tables
{
    char before[0x1500];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}

int sub_000000014024B130(Unit* pUnit, Skill_140366EF0* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403660C0(Game* pGame, Unit* pUnit, int nSkillId, int nLevel, int a5, int a6, int a7);   // 0x00000001403660C0
void sub_0000000140366D80(Game* pGame, Unit* pUnit, int nSkillId, int nLevel, int a5, int a6);   // 0x0000000140366D80
// iblis: differs the same object, seen through the types this unit names

inline int SKILLS_GetSkillLevel(Unit* pUnit, Skill_140366EF0* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    struct Level
    {
        int n;
    } tLevel;
    tLevel.n = pSkill->nLevel;
    if (bBonus && pSkill->nQuantity == -1)
    {
        tLevel.n += sub_000000014024B130(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(tLevel.n, GetTables(pUnit->tableIndex));
}

// non-original: the unit comes in a one-member struct (the same register), and the level is held in one; that gives the
// original's register choice
struct UnitArg
{
    Unit* p;                                // 0x00
};

// Applies the unit's current skill at its level (plus bonus levels when the skill has no quantity), capped to the
// maximum level.
// 0x0000000140366EF0
void sub_0000000140366EF0(Game* pGame, UnitArg tUnit)
{
    D2_ASSERT(tUnit.p);
    if (!tUnit.p->pPath)
        return;
    Skill_140366EF0* pSkill = tUnit.p->pPath->pFirst;
    if (!pSkill)
        return;
    const int nSkillId = pSkill->pTxt->nSkillId;
    const int nUsed = SKILLS_GetSkillLevel(tUnit.p, pSkill, 1);
    sub_00000001403660C0(pGame, tUnit.p, nSkillId, nUsed, 1, 0, 0);
    sub_0000000140366D80(pGame, tUnit.p, nSkillId, nUsed, tUnit.p->nTargetIndex, 0);
}

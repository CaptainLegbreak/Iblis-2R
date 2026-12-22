// Finds the unit's skill with the given id (not flagged at +0x4C) that should act: the first one found, replaced by
// one whose +0x44 is -1, or by one with a higher +0x38 while the kept one's +0x44 is set; then runs it with that
// skill's two stored values. Returns 1 when it ran, 0 otherwise.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2SkillsTxt{short nSkillId;};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x24 - 0x10];
    int nParam1;                                // 0x24
    int nParam2;                                // 0x28
    char pad2C[0x38 - 0x2C];
    int n38;                                // 0x38
    char pad3C[0x44 - 0x3C];
    int n44;                                // 0x44
    char pad48[4];
    int n4C;                                // 0x4C
};
struct D2SkillListStrc{D2SkillStrc* pFirstSkill;};
struct D2UnitStrc{char gap[0x100];D2SkillListStrc* pSkills;};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
void sub_0000000140471C80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nSkillId, int nParam1, int nParam2);   // 0x0000000140471C80

// 0x0000000140471F30
int sub_0000000140471F30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    if (!sub_000000014006CD90(pGame->version, nSkillId))
        return 0;
    D2_ASSERT(pUnit);
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return 0;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return 0;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->n4C == 0)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->n44 == -1)
                pBest = pSkill;
            else if (pBest->n44 != -1 && pSkill->n38 > pBest->n38)
                pBest = pSkill;
        }
    }
    if (!pBest)
        return 0;
    sub_0000000140471C80(pGame, pUnit, pBest, nSkillId, pBest->nParam1, pBest->nParam2);
    return 1;
}

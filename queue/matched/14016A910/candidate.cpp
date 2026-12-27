#include "D2Assert.h"

struct Record_1401B7560
{
    short nSkillId;                         // 0x00
};
struct Skill
{
    Record_1401B7560* record;               // 0x00
    Skill* pNextSkill;                            // 0x08
    int mode;                               // 0x10
    unsigned flags;                         // 0x14
    int exports[2];                         // 0x18
    unsigned x, y, param3, param4;          // 0x20
    unsigned modernParameters[4];           // 0x30
    int level, bonus, quantity, owner, charges, bExcluded;   // 0x40
};
struct SkillList
{
    Skill* first;                           // 0x00
};
struct Unit
{
    int type, cls;                          // 0x00
    char gap8[0xF8];
    SkillList* skills;                      // 0x100
};

Skill* SKILLS_AddSkill(Unit* u, int id);   // 0x0000000140248D50
void SKILLS_RefreshSkill(Unit* u, int id, int n);   // 0x0000000140248460

static __forceinline bool FindSkill(Unit* u, int id, int owner, Skill** out)
{
    if (!u->skills)
        return false;
    for (Skill* skill = u->skills->first; skill; skill = skill->pNextSkill)
    {
        if (skill->record->nSkillId == id && skill->owner == owner)
        {
            *out = skill;
            return true;
        }
    }
    return false;
}

static __forceinline Skill* GetSkillById(Unit* u, int id, int owner)
{
    Skill* found;
    if (FindSkill(u, id, owner, &found))
        return found;
    return nullptr;
}

static __forceinline Skill* GetHighestLevelSkill(Unit* u, int id)
{
    if (!u->skills)
        return nullptr;
    Skill* skill = u->skills->first;
    if (!skill)
        return nullptr;
    Skill* best = nullptr;
    for (; skill; skill = skill->pNextSkill)
    {
        if (skill->record->nSkillId == id && !skill->bExcluded)
        {
            if (!best)
                best = skill;
            else if (skill->owner == -1)
                best = skill;
            else if (best->owner != -1 && skill->level > best->level)
                best = skill;
        }
    }
    return best;
}

// When on, gives the unit skill 184 at level 1 (adding it if missing), refreshes it, and sets its best copy to mode 4.
// 0x000000014016A910
void sub_000000014016A910(Unit* u, int nUnused, int bOn)
{
    if (!bOn)
        return;
    D2_ASSERT(u);
    Skill* skill = GetSkillById(u, 184, -1);
    if (!skill)
        skill = SKILLS_AddSkill(u, 184);
    if (skill)
        skill->level = 1;
    SKILLS_RefreshSkill(u, 184, 0);
    Skill* best = GetHighestLevelSkill(u, 184);
    if (best)
        best->mode = 4;
}

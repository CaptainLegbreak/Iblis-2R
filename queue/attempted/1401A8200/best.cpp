#include "D2Assert.h"

struct Record_1401B7560
{
    short nSkillId;                         // 0x00
};
struct Skill
{
    Record_1401B7560* record;               // 0x00
    Skill* next;                            // 0x08
    int mode;                               // 0x10
    unsigned flags;                         // 0x14
    int exports[2];                         // 0x18
    unsigned x, y, param3, param4;          // 0x20
    unsigned modernParameters[2];           // 0x30
    int level, bonus, quantity, owner, charges, exclude;   // 0x38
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

Skill* sub_000000014028FD60(Unit* u, int id);   // 0x000000014028FD60
void sub_000000014028F470(Unit* u, int id, int n);   // 0x000000014028F470

static __forceinline Skill* GetSkillById(Unit* u, int id, int owner)
{
    if (!u->skills)
        return nullptr;
    Skill* skill = u->skills->first;
    while (skill && (skill->record->nSkillId != id || skill->owner != owner))
        skill = skill->next;
    return skill;
}

static __forceinline Skill* GetHighestLevelSkill(Unit* u, int id)
{
    if (!u->skills)
        return nullptr;
    Skill* best = nullptr;
    for (Skill* skill = u->skills->first; skill; skill = skill->next)
    {
        if (skill->record->nSkillId == id && !skill->exclude)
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
// 0x00000001401A8200
void sub_00000001401A8200(Unit* u, int nUnused, int bOn)
{
    if (!bOn)
        return;
    D2_ASSERT(u);
    Skill* skill = GetSkillById(u, 184, -1);
    if (!skill)
        skill = sub_000000014028FD60(u, 184);
    if (skill)
        skill->level = 1;
    sub_000000014028F470(u, 184, 0);
    Skill* best = GetHighestLevelSkill(u, 184);
    if (best)
        best->mode = 4;
}

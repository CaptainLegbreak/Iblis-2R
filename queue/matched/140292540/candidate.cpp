// Non-original minimal skill-list/record/unit prefixes.
struct SkillRecord{short id;};struct Skill{SkillRecord* record;Skill* next;char pad[0x2c];int level;char gap[4];int owner;};struct Skills{Skill* first;};struct Unit{char pad[0x100];Skills* skills;};
Skill* sub_000000014028FD60(Unit*,int); // 0x000000014028FD60
void sub_000000014028FEF0(void*,int,unsigned char,unsigned char,int); // 0x000000014028FEF0
void sub_000000014028F470(Unit*,int,int); // 0x000000014028F470
// Non-original optional lookup result models an absent skill without changing the pointed-to object.
inline Skill* Find(Unit* unit,int id){if(unit->skills){auto skill=unit->skills->first;while(skill){if(skill->record->id==id&&skill->owner==-1)return skill;skill=skill->next;}}return nullptr;}
// The lookup's result, or null when the unit doesn't have the skill.
inline Skill* Get(Unit*unit,int id){Skill*s=Find(unit,id);if(s)return s;return nullptr;}
// 0x0000000140292540
void sub_0000000140292540(Unit* unit,int id,int level){if(!unit)return;Skill* skill=Get(unit,id);if(!skill){if(level<=0)return;skill=sub_000000014028FD60(unit,id);if(!skill)return;sub_000000014028FEF0(unit,id,0,0,0);}if(skill->owner==-1){skill->level=level;sub_000000014028F470(unit,id,0);}}

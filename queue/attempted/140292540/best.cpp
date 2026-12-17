// iblis: std:c++17
#include <optional>
// Non-original minimal skill-list/record/unit prefixes.
struct Record{short id;};struct Skill{Record* record;Skill* next;char pad[0x2c];int level;char gap[4];int owner;};struct Skills{Skill* first;};struct Unit{char pad[0x100];Skills* skills;};
Skill* sub_000000014028FD60(Unit*); // 0x000000014028FD60
void sub_000000014028FEF0(Unit*,int,int,int); // 0x000000014028FEF0
void sub_000000014028F470(Unit*,int,int); // 0x000000014028F470
// Non-original optional lookup result models an absent skill without changing the pointed-to object.
inline std::optional<Skill*> Find(Unit* unit,int id){if(!unit->skills)return std::nullopt;for(auto skill=unit->skills->first;skill;skill=skill->next)if(skill->record->id==id&&skill->owner==-1)return skill;return std::nullopt;}
// 0x0000000140292540
void sub_0000000140292540(Unit* unit,int id,int level){if(!unit)return;auto found=Find(unit,id);Skill* skill=found.value_or(nullptr);if(!skill){if(level<=0)return;skill=sub_000000014028FD60(unit);if(!skill)return;sub_000000014028FEF0(unit,id,0,0);}if(skill->owner==-1){skill->level=level;sub_000000014028F470(unit,id,0);}}

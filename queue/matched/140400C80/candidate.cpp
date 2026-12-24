#include "D2Assert.h"
struct Record_1401B7560{char pad[0x190];int calc;};
struct SkillState{char pad[0x24];int value;};
struct SkillList{char pad[0x18];SkillState* active;};
struct Object_1401B5340{char pad[0x100];SkillList* skills;};
struct Game{char pad[0x106];unsigned char version;};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs Actual submitted006CD90 returns Record_1401B7560*, independently EQUAL; older void* declarations use untyped table views.
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
// 0x140400C80
int sub_0000000140400C80(Game* game,Object_1401B5340* unit,int id,int level){auto record=sub_0000000140067390(game->version,id);if(!record)return 0;D2_ASSERT(unit);if(!unit->skills)return 0;auto skill=unit->skills->active;if(!skill)return 0;skill->value=sub_000000014028D240(game->version,unit,record->calc,id,level);return 1;}

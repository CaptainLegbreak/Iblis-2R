#include "D2Assert.h"
struct Record_1401B7560{char pad[0x190];int calc;};
struct SkillState{char pad[0x24];int value;};
struct SkillList{char pad[0x18];SkillState* active;};
struct Object_1402019A0{char pad[0x100];SkillList* skills;};
struct Game{char pad[0x106];unsigned char version;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs Actual submitted006CD90 returns Record_1401B7560*, independently EQUAL; older void* declarations use untyped table views.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
// 0x14044C290
int sub_000000014044C290(Game* game,Object_1402019A0* unit,int id,int level){auto record=sub_000000014006CD90(game->version,id);if(!record)return 0;D2_ASSERT(unit);if(!unit->skills)return 0;auto skill=unit->skills->active;if(!skill)return 0;skill->value=sub_00000001402C1610(game->version,unit,record->calc,id,level);return 1;}

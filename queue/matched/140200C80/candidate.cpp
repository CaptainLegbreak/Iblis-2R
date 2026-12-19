#include "D2Assert.h"
struct Record_1401B7560{char pad[0x190];int calc;};
struct SkillState{char pad[0x24];int value,second;};
struct SkillList{char pad[0x18];SkillState* active;};
struct Object_1402019A0{char pad[0x100];SkillList* skills;char tail[0xb5];unsigned char version;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs Actual submitted006CD90 returns Record_1401B7560*, independently EQUAL; older void* declarations use untyped table views.
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
// 0x140200C80
int sub_0000000140200C80(Object_1402019A0* unit,int id,int level){unsigned char version;if(!unit)version=0;else version=unit->version;auto record=sub_000000014006CD90(version,id);if(!record)return 0;D2_ASSERT(unit);if(!unit->skills)return 0;auto skill=unit->skills->active;if(!skill)return 0;skill->second=skill->value=sub_00000001402C1610(version,unit,record->calc,id,level);return 1;}

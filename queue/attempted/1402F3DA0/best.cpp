#include "D2Assert.h"
// Non-original minimal skill-list selector prefix and forwarding ABI.
struct Skill;struct SkillList{void* unused;Skill* primary;Skill* secondary;};struct Unit{char p[0x100];SkillList* skills;};struct Context;
int sub_00000001402F3AB0(Context*,Unit*,int,int,Skill*,int,int); // 0x00000001402F3AB0
// 0x00000001402F3DA0
int sub_00000001402F3DA0(Context* context,Unit* unit,int arg3,int arg4,int primary,unsigned char flag){if(primary){D2_ASSERT(unit);auto skill=unit->skills->primary;int result=!skill;if(skill)return sub_00000001402F3AB0(context,unit,arg3,arg4,skill,1,flag);return result;}D2_ASSERT(unit);auto skill=unit->skills->secondary;if(!skill)return 1;return sub_00000001402F3AB0(context,unit,arg3,arg4,skill,1,flag);}

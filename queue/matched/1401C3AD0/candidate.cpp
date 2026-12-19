#include "D2Assert.h"
// Complete primary Client/UNIT/Missile.cpp4757, table-proved ClientStart40.
// Current version adds counter20 reset before evaluating the first client calculation.
struct Skill{char prefix[0x20];int counter,param1;};
struct Skills{char prefix[0x18];Skill*used;};
struct Unit{char prefix[0x100];Skills*skills;char gap108[0xB5];unsigned char version;};
struct Record_1401B7560{char prefix[0x16C];int clientCalc0;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto skills=u->skills;if(!skills)return nullptr;return skills->used;}
// 0x00000001401C3AD0
int sub_00000001401C3AD0(Unit*u,int id,int level){auto version=Version(u);auto record=sub_000000014006CD90(version,id);if(!record)return 0;auto skill=Used(u);if(!skill)return 0;skill->counter=0;skill->param1=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),record->clientCalc0,id,level);return 1;}



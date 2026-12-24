#include "D2Assert.h"
// Complete primary Client/UNIT/Missile.cpp4757, table-proved ClientStart40.
// Current version adds counter20 reset before evaluating the first client calculation.
struct Skill{char prefix[0x20];int counter,param1;};
struct Skills{char prefix[0x18];Skill*used;};
struct Unit{char prefix[0x100];Skills*skills;char gap108[0xB5];unsigned char version;};
struct Record_1401B7560{char prefix[0x16C];int clientCalc0;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline Skill*Used(Unit*u){D2_ASSERT(u);auto skills=u->skills;if(!skills)return nullptr;return skills->used;}
// 0x000000014017DB70
int sub_000000014017DB70(Unit*u,int id,int level){auto version=Version(u);auto record=sub_0000000140067390(version,id);if(!record)return 0;auto skill=Used(u);if(!skill)return 0;skill->counter=0;skill->param1=sub_000000014028D240(version,reinterpret_cast<Object_1401B5340*>(u),record->clientCalc0,id,level);return 1;}



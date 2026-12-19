#include "D2Assert.h"
struct Unit{char prefix[0x124];unsigned flags;int unknown128,extra;char unknown130[0x8D];unsigned char version;};
struct SkillRecord{char prefix[0x16C];int cltCalc0;};
SkillRecord*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs same actual Skill row cltCalc0 16C projection.
int sub_0000000140200DF0(Unit*,int); // 0x140200DF0
int sub_00000001402E4EE0(unsigned char,int,int); // 0x1402E4EE0
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x1402C1610
void sub_00000001401BB980(Unit*,Unit*,int,int,int,int,int,int); // 0x1401BB980
// Actual current StartUnitEffect extraDWORD slot inserted before velocity; all EIGHT source/current slots retained including old fourth-1.
struct Tables{char prefix[0x1160];int missiles;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B dataset slots and missiles1160 projection.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missiles;}
// non-original unsigned32 physical value view preserves actual field bits and nullallones.
inline unsigned Extra(Unit*u){unsigned value=~0u;if(u)value=static_cast<unsigned>(u->extra);return value;}
// Complete primary Client/UNIT/Missile.cpp5132, allthree actualinputs; known ordinary opaque helpers unchanged.
// 0x1401C0400
int sub_00000001401C0400(Unit*u,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;int missile=sub_0000000140200DF0(u,id);if(missile<0||missile>=Count(version))return 0;if(u)u->flags|=0x40;int velocity=sub_00000001402E4EE0(version,missile,level);velocity+=sub_00000001402C1610(version,reinterpret_cast<Object_1402019A0*>(u),row->cltCalc0,id,level);sub_00000001401BB980(u,u,missile,-1,id,level,Extra(u),velocity);return 1;}


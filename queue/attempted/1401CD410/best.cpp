#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc {char prefix[0x124];unsigned flags,flagsEx;char tail[0x91];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual source-proved descriptor");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x00000001401316E0

struct Record_1401B75D0 {char prefix[0x38];short skill,missile;char tail[8];};
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x00000001401B75D0
struct Tables {char prefix[0x1160];int missileCount;char p1164[0x8C];int skillCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct Record_1401B7560 {char prefix[0x140];short missile;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
__forceinline Record_1401B7560*GetSkills(unsigned char v,int id){if(id<GetTables(v)->skillCount&&id>=0)return sub_000000014006CD90(v,id);return nullptr;}
// Complete primary PlrSkills843 StateStartMissile; modern local castId=-1 and observed record-access hierarchy.
// 0x00000001401CD410
void sub_00000001401CD410(D2UnitStrc*u,int state){auto version=Version(u);auto row=sub_00000001401B75D0(version,state);if(!row||row->skill<0)return;auto skill=GetSkills(version,row->skill);if(!skill||skill->missile<0||skill->missile>=GetTables(version)->missileCount)return;
 D2MissileStrc p;memset(&p,0,sizeof p);p.owner=u;p.origin=u;p.missile=skill->missile;p.skill=row->skill;p.level=1;p.castId=-1;sub_00000001401316E0(&p,0);if(u){u->flagsEx|=0x40000;u->flags|=0x20;}}


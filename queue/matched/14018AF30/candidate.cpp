#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc {char prefix[0x124];unsigned flags,flagsEx;char tail[0x91];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual source-proved descriptor");
void*MISSILE_CreateClientMissile(D2MissileStrc*,int); // 0x0000000140110210

struct Record_140180910 {char prefix[0x38];short skill,missile;char tail[8];};
Record_140180910*sub_0000000140180910(unsigned char,int); // 0x0000000140180910
struct Tables {char prefix[0x1128];int missileCount;char p1164[0x8C];int skillCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
struct Record_1401B7560 {char prefix[0x140];short missile;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
__forceinline Record_1401B7560*GetSkills(unsigned char v,short id){if(id<GetTables(v)->skillCount&&id>=0)return sub_0000000140067390(v,id);return nullptr;}
// Complete primary PlrSkills843 StateStartMissile; modern local castId=-1 and observed record-access hierarchy.
// 0x000000014018AF30
void sub_000000014018AF30(D2UnitStrc*u,int state){auto version=Version(u);auto row=sub_0000000140180910(version,state);if(!row)return;const short id=row->skill;if(id<0)return;auto skill=GetSkills(version,id);if(!skill||skill->missile<0||skill->missile>=GetTables(version)->missileCount)return;
 D2MissileStrc p;memset(&p,0,sizeof p);p.owner=u;p.origin=u;p.missile=skill->missile;p.skill=row->skill;p.level=1;p.castId=-1;MISSILE_CreateClientMissile(&p,0);if(u){u->flagsEx|=0x40000;u->flags|=0x20;}}


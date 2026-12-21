#include "D2Assert.h"
// Complete SkillMonst.cpp415, MonsterTbls.cpp762 chain accessor; source anchored table14164C9F0 slot85.
struct D2GameStrc{char p[0x106];unsigned char version;};struct Record_1401B7560;
struct Unit{int type,classId;char p8[0x124-8];unsigned flags,flagsEx,context;};
struct SkillRecord{char p[0x68];short missile;};struct MonRecord{char p[0x86];unsigned char chain;char tail[0x1FC-0x87];};
struct Tables{char p0[0xF90];MonRecord*monsters;unsigned long long monsterCount;char pFA0[0x1160-0xFA0];int missileCount;};
struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
void* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct D2UnitStrc;
D2UnitStrc* sub_00000001403AF750(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x1403AF750
// Actual eleven-formal offset creator ABI also established by submitted445980; includes retail castcontext after skilllevel.
// Non-original inlining request for the real dataset accessor; native contains its ordinary version assertion and table lookup at both sites.
__forceinline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline unsigned ClassId(Unit*u){if(!u)return~0u;return u->classId;}
inline int Chain(unsigned char v,int id){auto t=Data(v);if(id>=0&&(unsigned long long)id<t->monsterCount)return t->monsters[id].chain;return 0;}
inline unsigned Context(Unit*u){if(!u)return~0u;return u->context;}
// 0x1404759A0
int UnholyBolt(D2GameStrc*g,Unit*u,int skill,int level){auto r=reinterpret_cast<SkillRecord*>(sub_000000014006CD90(g->version,skill));if(!r)return 0;int id=r->missile;if(id<0||id>=Data(g->version)->missileCount)return 0;if(u)u->flags|=0x40;id+=Chain(g->version,(int)ClassId(u));if(id<0||id>=Data(g->version)->missileCount)return 0;auto created=sub_00000001403AF750(g,id,reinterpret_cast<D2UnitStrc*>(u),skill,level,Context(u),0,0,0,0,0);if(created&&id!=81)reinterpret_cast<unsigned char*>(created)[0x1B4]=1;return 1;}

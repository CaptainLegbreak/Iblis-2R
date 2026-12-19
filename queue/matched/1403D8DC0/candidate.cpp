#include "D2Assert.h"
using Size=unsigned long long;
struct StatList;struct StatRecord;struct Record_1400F94C0;
struct D2UnitStrc{char before[0x88];StatList*stats;char gap[0x1BD-0x90];unsigned char version;};
struct D2GameStrc{char before[0x106];unsigned char version;char gap[0x16C-0x107];unsigned contextCounter;};
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_00000001403B4880(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int,int,int,int); // 0x00000001403B4880
struct Missile{char gap[0x38];unsigned char velocity;};
struct D2DataTablesStrc{char before[0x1158];Missile*missiles;Size count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
inline int Value(unsigned char v,StatList*s,int stat){if(!s)return 0;auto r=sub_00000001400F94C0(v,stat);if(!r)return 0;return GetTotal(s,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int Level(D2UnitStrc*u){if(!u)return 0;return Value(u->version,u->stats,12);}
inline int Velocity(unsigned char v){D2_ASSERT(v>=1&&v<=3);auto t=g_aDataTables[v].pDataTables;if(t->count<=119)return 0;return reinterpret_cast<unsigned char*>(t->missiles)[119*0x1CC+0xC0];}
// Proven actual unsigned context counter boundary from exactColdDamage3C7300.
inline unsigned NextContext(D2GameStrc*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Full primary MonsterUnique.cpp2099 and validated UMOD18/2.
// 0x00000001403D8DC0
void sub_00000001403D8DC0(D2GameStrc*g,D2UnitStrc*u,int mod,int unique){if(!unique)return;int rawLevel=Level(u);unsigned char version=g->version;int level=Max(1,rawLevel/2);int velocity=Velocity(version);sub_00000001403B4880(g,u,u,194,0,level,NextContext(g),velocity);}





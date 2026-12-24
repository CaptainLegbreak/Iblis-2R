#include "D2Assert.h"
extern "C" void*__cdecl memset(void*,int,unsigned long long);
#pragma intrinsic(memset)
struct D2UnitStrc {char prefix[0x1BD];unsigned char version;};
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner,*origin,*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg,input9;char payload7C[0x1C];};
static_assert(sizeof(D2MissileStrc)==0x98,"actual source-proved descriptor");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x0000000140110210

struct Record_140180910 {char prefix[0x38];short skill,missile;char tail[8];};
Record_140180910*sub_0000000140180910(unsigned char,int); // 0x0000000140180910
void sub_00000001400B96B0(D2UnitStrc*,int,int); // 0x00000001400B96B0
struct Tables {char prefix[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Complete primary PlrSkills1181 StateCreateMissile, validated prefix table18.
// Current cast identifier -1 and dataset snapshot are local modern source adaptations; ordinary factories opaque.
// 0x000000014018BAC0
void sub_000000014018BAC0(D2UnitStrc*u,int state){const auto version=Version(u);sub_00000001400B96B0(u,5,0);auto row=sub_0000000140180910(version,state);if(!row)return;if(row->missile<0||row->missile>=GetTables(version)->missileCount)return;
 D2MissileStrc p;memset(&p,0,sizeof p);p.owner=u;p.origin=u;p.missile=row->missile;p.skill=row->skill>=0?row->skill:0;p.level=1;p.castId=-1;sub_0000000140110210(&p,0);
}

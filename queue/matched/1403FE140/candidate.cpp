// Complete actual SkillAss1605 progressive calculation, distinct unit-version rowlookup and game-version formulaevaluation preserved.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2UnitStrc{char gap[0x1bd];unsigned char version;};
struct Record_1401B7560{char gap0[0x24];unsigned flags0;char gap28[0x30];unsigned progressive[3];char gap64[2];short missiles[4];char gap6e[6];short auraStat;char gap76[0x2a];short auraState;char gapa2[0x24a];};
static_assert(sizeof(Record_1401B7560)==0x2ec,"actual skill row extent");
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
// iblis: differs canonical Record_1401B7560* return proved by actual fullsubmitteddefinition rather than older void* callers; real fields24/58/66/68/74/A0 in2EC.
struct Tables{char gap0[0x298];int stateCount;char gap2d4[0xfc4];int statCostCount;};
struct D2DataTablesSlotStrc{Tables*data;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
struct StatList;struct StatRecord;struct Record_1400DD5D0;
StatList* sub_000000014020EC20(D2UnitStrc*,int); // 0x000000014020EC20
// iblis: differs actual ordinary GetStatListFromUnitAndState two-slot ABI with opaque same statlistpointer result/prefix as fullmatchedEntry pointer.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->stateCount;}
__forceinline int StatCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->statCostCount;}
inline int Stat(unsigned char v,StatList*list,int id,unsigned short layer){auto rec=sub_00000001400DD5D0(v,id);if(!rec)return 0;return BaseStat(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(rec));}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))

int sub_000000014028D240(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x000000014028D240
// iblis: differs same actual five-slot version-leading skill evaluation API; unsignedcalc is identical full32-bit field representation.
// 0x00000001403FE140
int sub_00000001403FE140(D2GameStrc*g,D2UnitStrc*u,int skill,int level){unsigned char v=Version(u);auto rec=sub_0000000140067390(v,skill);if(!rec)return 0;if(!(rec->flags0&4))return sub_000000014028D240(g->version,u,rec->progressive[0],skill,level);if(rec->auraState>=0&&rec->auraState<StateCount(v)){if(rec->auraStat<0||rec->auraStat>=StatCount(v))return sub_000000014028D240(g->version,u,rec->progressive[0],skill,level);auto list=sub_000000014020EC20(u,rec->auraState);if(!list)return sub_000000014028D240(g->version,u,rec->progressive[0],skill,level);int index=Stat(v,list,rec->auraStat,0);index=D2_MIN(D2_MAX(index,1),3);return sub_000000014028D240(g->version,u,rec->progressive[index-1],skill,level);}return sub_000000014028D240(g->version,u,rec->progressive[0],skill,level);}

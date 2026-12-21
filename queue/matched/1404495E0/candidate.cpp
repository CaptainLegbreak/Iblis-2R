// Complete actual SkillAss1573 progressive missile selection, modern per-unit version getter and real count/stat wrappers.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2UnitStrc{char gap[0x1bd];unsigned char version;};
struct Record_1401B7560{char gap0[0x24];unsigned flags0;char gap28[0x30];unsigned progressive[3];char gap64[2];short missiles[4];char gap6e[6];short auraStat;char gap76[0x2a];short auraState;char gapa2[0x24a];};
static_assert(sizeof(Record_1401B7560)==0x2ec,"actual skill row extent");
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs canonical Record_1401B7560* return proved by actual fullsubmitteddefinition rather than older void* callers; real fields24/58/66/68/74/A0 in2EC.
struct Tables{char gap0[0x2d0];int stateCount;char gap2d4[0xfc4];int statCostCount;};
struct D2DataTablesSlotStrc{Tables*data;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs same canonical16B slotprefix and actual readonly signed count fields2D0/1298.
struct StatList;struct StatRecord;struct Record_1400F94C0;
StatList* sub_0000000140254A60(D2UnitStrc*,int); // 0x0000000140254A60
// iblis: differs actual ordinary GetStatListFromUnitAndState two-slot ABI with opaque same statlistpointer result/prefix as fullmatchedEntry pointer.
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->stateCount;}
__forceinline int StatCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->statCostCount;}
inline int Stat(unsigned char v,StatList*list,int id,unsigned short layer){auto rec=sub_00000001400F94C0(v,id);if(!rec)return 0;return BaseStat(list,(id<<16)+layer,reinterpret_cast<StatRecord*>(rec));}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))

// 0x00000001404495E0
int sub_00000001404495E0(D2UnitStrc*u,int skill){unsigned char v=Version(u);auto rec=sub_000000014006CD90(v,skill);if(!rec)return -1;if(!(rec->flags0&4))return rec->missiles[1];if(rec->auraState<0||rec->auraState>=StateCount(v))return rec->missiles[1];if(rec->auraStat<0||rec->auraStat>=StatCount(v))return rec->missiles[1];auto list=sub_0000000140254A60(u,rec->auraState);if(!list)return rec->missiles[1];int index=Stat(v,list,rec->auraStat,0);index=D2_MIN(D2_MAX(index,1),3);return rec->missiles[index];}

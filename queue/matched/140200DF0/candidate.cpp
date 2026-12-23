#include "D2Assert.h"
struct D2UnitStrc{char prefix[0x1BD];unsigned char version;};
struct SkillRecord{char prefix[0x24];unsigned flags;char gap28[0x4C];short auraStat;char gap76[0x2A];short auraState;char gapA2[0x9C];short missiles[4];};
struct Tables{char prefix[0x2D0];int statesCount;char gap2D4[0xFC4];int statsCount;};

struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B dataset slots and states2D0/statcost1298 projection.
SkillRecord*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual current Skill row flags24/stat74/stateA0/missiles13E projection.
struct Unit_140254A60;struct Entry_140254A60;struct StatList;struct StatRecord;struct Record_1400F94C0;
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x140254A60
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int ListStat(unsigned char v,Entry_140254A60*list,int id){auto row=sub_00000001400F94C0(v,id);if(!row)return 0;return BaseStat(reinterpret_cast<StatList*>(list),id<<16,reinterpret_cast<StatRecord*>(row));}
// Complete primary Client/UI/SkillDesc.cpp616, actual current source-identified row/count adaptation only.
// 0x140200DF0
int sub_0000000140200DF0(D2UnitStrc*u,int id){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return -1;if(!(row->flags&4))return row->missiles[1];if(row->auraState<0||row->auraState>=GetTables(version)->statesCount||row->auraStat<0||row->auraStat>=GetTables(version)->statsCount)return row->missiles[1];auto list=sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(u),row->auraState);if(!list)return row->missiles[1];int index=ListStat(version,list,row->auraStat);index=((index>1?index:1)<3?(index>1?index:1):3);return row->missiles[index];}

#include "D2Assert.h"
struct D2UnitStrc{char prefix[0x1BD];unsigned char version;};
struct SkillRecord{char prefix[0x24];unsigned flags;char gap28[0x4C];short auraStat;char gap76[0x2A];short auraState;char gapA2[0x9C];short missiles[4];};
struct Tables{char prefix[0x298];int statesCount;char gap2D4[0xFC4];int statsCount;};

struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16B dataset slots and states2D0/statcost1298 projection.
SkillRecord*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs actual current Skill row flags24/stat74/stateA0/missiles13E projection.
struct Unit_14020EC20;struct Entry_14020EC20;struct StatList;struct StatRecord;struct Record_1400DD5D0;
Entry_14020EC20*sub_000000014020EC20(Unit_14020EC20*,int); // 0x14020EC20
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x14020BB00
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int ListStat(unsigned char v,Entry_14020EC20*list,int id){auto row=sub_00000001400DD5D0(v,id);if(!row)return 0;return BaseStat(reinterpret_cast<StatList*>(list),id<<16,reinterpret_cast<StatRecord*>(row));}
// Complete primary Client/UI/SkillDesc.cpp616, actual current source-identified row/count adaptation only.
// 0x1401B4790
int sub_00000001401B4790(D2UnitStrc*u,int id){auto version=Version(u);auto row=sub_0000000140067390(version,id);if(!row)return -1;if(!(row->flags&4))return row->missiles[1];if(row->auraState<0||row->auraState>=GetTables(version)->statesCount||row->auraStat<0||row->auraStat>=GetTables(version)->statsCount)return row->missiles[1];auto list=sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(u),row->auraState);if(!list)return row->missiles[1];int index=ListStat(version,list,row->auraStat);index=((index>1?index:1)<3?(index>1?index:1):3);return row->missiles[index];}

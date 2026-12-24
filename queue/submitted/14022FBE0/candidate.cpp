#include "D2Assert.h"
// Complete Items.cpp2833 SetDefenseOrDamage +ItemTbls669 record lookup. Modern armor clamp explicitly adapted from owned current body.
struct StatList;struct StatRecord;
struct D2UnitStrc{int type,cls;char p8[0x80];StatList*stats;char p90[0x12D];unsigned char version;};
struct ItemRecord{char p0[0xD8];int maxAc;char pDC[0x33];unsigned char min,max,minMis,maxMis,min2,max2;char tail115[0x1C0 - 0x115];};
static_assert(sizeof(ItemRecord)==0x1C0,"actual Items448 row");
struct Table_140761FF0;
struct Tables{char p0[0x220];const Table_140761FF0*linker;char p260[0x15A0 - 0x228];ItemRecord*items;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
StatRecord*FindStat(unsigned char,int); // 0x00000001400DD5D0
int Base(StatList*,int,StatRecord*); // 0x000000014020BB00
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
int ITEMS_GetBaseCode(D2UnitStrc*); // 0x00000001402275A0
int ITEMS_IsThrowable(D2UnitStrc*); // 0x0000000140228C10
int ITEMSIsA(void*,int); // 0x000000014022CD00
int LinkIndex(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
__forceinline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline ItemRecord*Record(D2UnitStrc*u,unsigned code,int*out){auto t=GetTables(Version(u));int id=LinkIndex(t->linker,code);if(id<0){*out=0;return nullptr;}*out=id;return &t->items[id];}
__forceinline int BaseStat(D2UnitStrc*u,int stat){auto r=FindStat(u->version,stat);if(!r)return 0;auto s=u->stats;if(!s)return 0;return Base(s,stat<<16,r);}
// 0x000000014022FBE0
void ITEMS_SetDefenseOrDamage(D2UnitStrc*item,int stat){int id;auto row=Record(item,ITEMS_GetBaseCode(item),&id);if(!row)return;switch(stat){
 case 16:case 31:if(ITEMSIsA(item,50)&&row->maxAc){int armor=BaseStat(item,31);if(armor<=row->maxAc)armor=row->maxAc+1;STATLIST_SetUnitStat(item,31,armor,0);}break;
 case 17:case 22:if(ITEMSIsA(item,45)){int max=BaseStat(item,22);if(row->max&&max<row->max)STATLIST_SetUnitStat(item,22,row->max,0);int max2=BaseStat(item,24);if(row->max2&&max2<row->max2)STATLIST_SetUnitStat(item,24,row->max2,0);int maxMis=BaseStat(item,160);if(ITEMS_IsThrowable(item)&&row->maxMis&&maxMis<row->maxMis)STATLIST_SetUnitStat(item,160,row->maxMis,0);}break;
 case 18:case 21:if(ITEMSIsA(item,45)){int min=BaseStat(item,21);if(row->min&&min<row->min)STATLIST_SetUnitStat(item,21,row->min,0);int min2=BaseStat(item,23);if(row->min2&&min2<row->min2)STATLIST_SetUnitStat(item,23,row->min2,0);int minMis=BaseStat(item,159);if(ITEMS_IsThrowable(item)&&row->minMis&&minMis<row->minMis)STATLIST_SetUnitStat(item,159,row->minMis,0);}break;
 default:break;
}}

// Supported Codex ItemMods.cpp730 ITEMMODS_SetItemBaseStats; current property13 confirms role.
#include "D2Assert.h"
struct StatList;struct Context_14020BB00;struct Item_14020BB00;struct Record_1400DD5D0;
struct Unit {int type,classId;char gap8[0x80];Context_14020BB00*stats;char gap90[0x12d];unsigned char version;};
struct ItemRecord {char gap[0xd8];int maxAC;char gapdc[0x33];unsigned char minDamage,maxDamage,minMissile,maxMissile,minTwoHand,maxTwoHand;char tail[0x1c0-0x115];};
struct Table_140761FF0;
struct DataTables {char gap[0x220];Table_140761FF0*itemCodeLink;char gap228[0x1378];ItemRecord*items;};
struct TableSlot {DataTables*tables;void*unused;};
extern TableSlot g_aDataTables[4]; // 0x141D259C0
// iblis: differs the same record under this unit's own type name
int sub_00000001402275A0(Unit*); // 0x1402275A0
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x140761FF0
int ITEMSIsA(Unit*,int); // 0x14022CD00
// iblis: differs the same record under this unit's own type name
int sub_0000000140228C10(Unit*); // 0x140228C10
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int sub_000000014020BB00(Context_14020BB00*,int,Item_14020BB00*); // 0x14020BB00
// iblis: differs the same record under this unit's own type name
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x14020E5D0
// Real inline table lookup and null-safe unit base-stat accessor, partial proved layout views.
inline ItemRecord* ItemRecordFromCode(unsigned char version,unsigned code,int*out){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;int id=sub_0000000140761FF0(tables->itemCodeLink,code);if(id<0)return nullptr;*out=id;return tables->items+id;}
inline int GetUnitBaseStat(Unit*unit,int stat,unsigned short layer){if(!unit)return 0;auto record=sub_00000001400DD5D0(unit->version,stat);if(!record)return 0;if(!unit->stats)return 0;return sub_000000014020BB00(unit->stats,(stat<<16)+layer,reinterpret_cast<Item_14020BB00*>(record));}
// 0x140283E90
void sub_0000000140283E90(unsigned char version,Unit*item,int stat){
 int itemId;auto record=ItemRecordFromCode(version,sub_00000001402275A0(item),&itemId);if(record){switch(stat){
 case 16:case 31:if(ITEMSIsA(item,50)&&record->maxAC){
 // Retail version delta: observed base value is compared directly; old Codex preincrement absent.
 int value=GetUnitBaseStat(item,31,0);if(value<=record->maxAC)value=record->maxAC+1;STATLIST_SetUnitStat(item,31,value,0);}break;
 case 17:case 22:if(ITEMSIsA(item,45)){if(record->maxDamage)STATLIST_SetUnitStat(item,22,record->maxDamage,0);if(record->maxTwoHand)STATLIST_SetUnitStat(item,24,record->maxTwoHand,0);if(sub_0000000140228C10(item)&&record->maxMissile)STATLIST_SetUnitStat(item,160,record->maxMissile,0);}break;
 case 18:case 21:if(ITEMSIsA(item,45)){if(record->minDamage)STATLIST_SetUnitStat(item,21,record->minDamage,0);if(record->minTwoHand)STATLIST_SetUnitStat(item,23,record->minTwoHand,0);if(sub_0000000140228C10(item)&&record->minMissile)STATLIST_SetUnitStat(item,159,record->minMissile,0);}break;
 default:return;}}
}

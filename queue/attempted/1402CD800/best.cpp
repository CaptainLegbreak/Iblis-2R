// Supported Codex ItemMods.cpp730 ITEMMODS_SetItemBaseStats; current property13 confirms role.
#include "D2Assert.h"
struct StatList;struct Context_140250EA0;struct Item_140250EA0;struct Record_1400F94C0;
struct Unit {int type,classId;char gap8[0x80];Context_140250EA0*stats;char gap90[0x12d];unsigned char version;};
struct ItemRecord {char gap[0xd8];int maxAC;char gapdc[0x33];unsigned char minDamage,maxDamage,minMissile,maxMissile,minTwoHand,maxTwoHand;char tail[0x1c0-0x115];};
struct Table_1407D2F30;
struct DataTables {char gap[0x258];Table_1407D2F30*itemCodeLink;char gap260[0x1360];ItemRecord*items;};
struct TableSlot {DataTables*tables;void*unused;};
extern TableSlot g_0000000141E14C40[4]; // 0x141E14C40
int sub_000000014026E470(Unit*); // 0x14026E470
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x1407D2F30
int sub_0000000140273980(Unit*,int); // 0x140273980
int sub_000000014026FA00(Unit*); // 0x14026FA00
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250EA0(Context_140250EA0*,int,Item_140250EA0*); // 0x140250EA0
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x140254410
// Real inline table lookup and null-safe unit base-stat accessor, partial proved layout views.
inline ItemRecord* ItemRecordFromCode(unsigned char version,unsigned code,int*out){D2_ASSERT(version>=1&&version<=3);auto tables=g_0000000141E14C40[version].tables;int id=sub_00000001407D2F30(tables->itemCodeLink,code);if(id<0)return nullptr;*out=id;return tables->items+id;}
inline int GetUnitBaseStat(Unit*unit,int stat,unsigned short layer){if(!unit)return 0;auto record=sub_00000001400F94C0(unit->version,stat);if(!record)return 0;if(!unit->stats)return 0;return sub_0000000140250EA0(unit->stats,(stat<<16)+layer,reinterpret_cast<Item_140250EA0*>(record));}
// 0x1402CD800
void sub_00000001402CD800(unsigned char version,Unit*item,int stat){
 int itemId;auto record=ItemRecordFromCode(version,sub_000000014026E470(item),&itemId);if(record){switch(stat){
 case 16:case 31:if(sub_0000000140273980(item,50)&&record->maxAC){
 // Retail version delta: observed base value is compared directly; old Codex preincrement absent.
 int value=GetUnitBaseStat(item,31,0);if(value<=record->maxAC)value=record->maxAC+1;sub_0000000140254410(item,31,value,0);}break;
 case 17:case 22:if(sub_0000000140273980(item,45)){if(record->maxDamage)sub_0000000140254410(item,22,record->maxDamage,0);if(record->maxTwoHand)sub_0000000140254410(item,24,record->maxTwoHand,0);if(sub_000000014026FA00(item)&&record->maxMissile)sub_0000000140254410(item,160,record->maxMissile,0);}break;
 case 18:case 21:if(sub_0000000140273980(item,45)){if(record->minDamage)sub_0000000140254410(item,21,record->minDamage,0);if(record->minTwoHand)sub_0000000140254410(item,23,record->minTwoHand,0);if(sub_000000014026FA00(item)&&record->minMissile)sub_0000000140254410(item,159,record->minMissile,0);}break;
 default:return;}}
}

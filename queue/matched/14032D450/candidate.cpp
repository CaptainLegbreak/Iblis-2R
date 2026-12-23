#include "D2Assert.h"
struct Unit;struct StatList;struct Record_1400F94C0;
struct Extra{void*inventory;Unit*previous;Unit*next;};struct ItemData{char gap[0xa0];Extra extra;};
struct Unit{unsigned type;int classId;char gap8[8];ItemData*data;char pad18[0x70];StatList*stats;char pad90[0x12d];unsigned char version;};
struct Inventory{unsigned signature;char gap4[0xc];Unit*first;char gap18[0x28];Unit*cursor;};
struct Record{char gap[0x80];unsigned code;char pad84[0xb6];unsigned char quest,diff;char tail[0x84];};
struct D2UnitStrc;
int sub_000000014026E470(D2UnitStrc*); // 0x000000014026E470
Record*sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
// iblis: differs actual1C0-byte itemrecord, consumed code80 and quest13A/diff13B only.
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,unsigned,Record_1400F94C0*); // 0x0000000140250F10
// iblis: differs same actual total-stat opaque entry, three physical slots and statcostrecord identity retained.
struct Tables{char gap[0x15c0];Record*items;unsigned count;};struct D2DataTablesSlotStrc{Tables*t;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs same actual sixteen-byte data bank slots, itemtable15C0/countDWORD15C8.
__forceinline Tables*Table(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline Record*InlineRecord(unsigned char v,unsigned id){auto t=Table(v);const unsigned& idRef = id;
if(idRef>=t->count)return nullptr;return&t->items[idRef];}
__forceinline unsigned InlineCode(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto r=sub_000000014025BCE0(u->version,u->classId);if(!r)return 0;return r->code;}
__forceinline int Difficulty(Unit*u){auto list=u->stats;if(!list)return 0;auto record=sub_00000001400F94C0(u->version,356);if(!record)return 0;return sub_0000000140250F10(list,356u<<16,record);}
__forceinline bool Qualifies(Unit*u,Record*r,unsigned char diff){if(r->quest&&r->diff&&Difficulty(u)==diff)return true;return !r->quest||!r->diff;}
__forceinline Inventory*Valid(Inventory*i){if(!i||i->signature!=0x1020304)return nullptr;return i;}
__forceinline Unit*First(Inventory*i){if(!Valid(i))return nullptr;return i->first;}
__forceinline Unit*Next(Unit*u){if(u->type!=4)return nullptr;if(!u->data)return nullptr;Extra*extra=&u->data->extra;if(!extra)return nullptr;return extra->next;}
// Inferred modern inventory-only extraction of complete primary Items.cpp1858 FindQuestItem. Actual current callerABI inventory/code/difficulty and exactdifficulty+bothquestflags are corroborated wholeflow, not copied from medium oldABI hint. Currentloop has no old inventorypage filter. All dependencies positivelyidentified ordinary item/stat gameplay.
// 0x000000014032D450
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff){if(!Valid(pInventory))return nullptr;Unit*pCursor=pInventory->cursor;Unit*const& cursor=pCursor;if(cursor&&sub_000000014026E470(reinterpret_cast<D2UnitStrc*>(cursor))==code){auto record=sub_000000014025BCE0(cursor->version,cursor->classId);if(Qualifies(cursor,record,diff))return cursor;}for(auto item=First(pInventory);item;item=Next(item)){D2_ASSERT(item->type==4);if(InlineCode(item)==code){auto record=InlineRecord(item->version,item->classId);if(Qualifies(item,record,diff))return item;}}return nullptr;}


#include "D2Assert.h"
// Non-original inventory/grid/item prefix model, retaining real fixed four belt slots and record predicate.
struct Unit{int type;unsigned classId;char p8[0x1b5];unsigned char version;};struct Inventory{unsigned signature;};struct Grid{char p[0x18];Unit** items;};struct GridInfo;
extern GridInfo g_BeltGridInfo; // 0x0000000141995930
struct Record_14025BCE0{char p[0x141];unsigned char special;char tail[0x7e];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
int sub_000000014026FB20(Unit*,Unit*); // 0x000000014026FB20
// 0x000000014026FBE0
int sub_000000014026FBE0(Inventory* inventory,Unit* item){D2_ASSERT(item);D2_ASSERT(item->type==4);auto record=sub_000000014025BCE0(item->version,item->classId);D2_ASSERT(record);if(record->special)return 1;if(!inventory||inventory->signature!=0x1020304||item->type!=4)return 0;auto grid=INVENTORY_GetGrid(inventory, 1, (const Info*)&g_BeltGridInfo);if(!grid)return 0;for(int i=0;i<4;++i){auto current=grid->items[i];if(current&&sub_000000014026FB20(item,current))return 1;}return 0;}

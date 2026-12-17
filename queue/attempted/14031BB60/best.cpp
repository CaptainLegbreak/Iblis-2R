struct Unit;struct Unit_14027D6D0;
int sub_000000014026E900(Unit*,Unit*,void*,void*,void*,void*,int); // 0x000000014026E900
int sub_000000014026E350(Unit*); // 0x000000014026E350
int sub_0000000140273980(void*,int); // 0x0000000140273980
void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct Inventory{unsigned signature;};struct Grid{char p0[0x18];Unit** items;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* sub_0000000140285100(Inventory*,int,GridInfo*); // 0x0000000140285100
inline Grid* GetGrid(Inventory* inventory){if(inventory->signature!=0x1020304)return nullptr;return sub_0000000140285100(inventory,0,&g_GridInfo);}
__forceinline Unit* Slot(Inventory* inventory,bool second){if(!inventory)return nullptr;auto grid=GetGrid(inventory);if(!grid)return nullptr;return grid->items[second?5:4];}
// Non-original inventory/grid prefix, canonical unit pointer views and observed null argument widths.
// 0x000000014031BB60
int sub_000000014031BB60(Unit* owner,Unit* item){int result=sub_000000014026E900(item,owner,0,0,0,0,0);if(result){if(sub_000000014026E350(item)){auto inventory=(Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)owner);auto other=Slot(inventory,false);if(other==item)other=Slot(inventory,true);if(!other)return 0;if(!sub_0000000140273980(other,sub_000000014026E350(item)))return 0;}}return result;}




// Non-original inventory/item link prefixes and exact unit stat-getter source shape.
struct Unit;struct Link{char pad[0x28];Unit* next;};struct ItemData{char pad[0xa0];Link link;};struct StatList;struct Unit{int type;char pad[0xc];ItemData* data;char gap[0x70];StatList* stats;char tail[0x12d];unsigned char version;};struct Inventory{unsigned signature;};struct Grid{Unit* first;};struct GridInfo;struct Record_1400DD5D0{char aData[0x144];};struct StatRecord;
extern GridInfo g_GridInfo; // 0x00000001418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110
int sub_000000014022E4E0(Unit*,Unit*); // 0x000000014022E4E0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
int sub_000000014022B9A0(Unit*); // 0x000000014022B9A0
inline Unit* Next(Unit* item){if(item->type!=4||!item->data)return nullptr;auto link=&item->data->link;if(!link)return nullptr;return link->next;}
inline int Quantity(Unit* item){auto stats=item->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(item->version,70);if(!record)return 0;return sub_000000014020BB70(stats,0x460000,(StatRecord*)record);}
// 0x0000000140240130
Unit* sub_0000000140240130(Inventory* inventory,Unit* value,Unit* start){if(!inventory||inventory->signature!=0x1020304)return nullptr;auto grid=INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);if(!grid)return nullptr;auto item=grid->first;if(start){while(item&&item!=start)item=Next(item);if(!item)return nullptr;}if(!item)return nullptr;for(;item;item=Next(item)){if(sub_000000014022E4E0(item,value)&&Quantity(item)<sub_000000014022B9A0(item))return item;}return nullptr;}

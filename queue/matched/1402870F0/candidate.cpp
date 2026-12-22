// Non-original inventory/item link prefixes and exact unit stat-getter source shape.
struct Unit;struct Link{char pad[0x28];Unit* next;};struct ItemData{char pad[0xa0];Link link;};struct StatList;struct Unit{int type;char pad[0xc];ItemData* data;char gap[0x70];StatList* stats;char tail[0x12d];unsigned char version;};struct Inventory{unsigned signature;};struct Grid{Unit* first;};struct GridInfo;struct Record_1400F94C0{char aData[0x144];};struct StatRecord;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
int sub_00000001402751B0(Unit*,Unit*); // 0x00000001402751B0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
int sub_00000001402726B0(Unit*); // 0x00000001402726B0
inline Unit* Next(Unit* item){if(item->type!=4||!item->data)return nullptr;auto link=&item->data->link;if(!link)return nullptr;return link->next;}
inline int Quantity(Unit* item){auto stats=item->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(item->version,70);if(!record)return 0;return sub_0000000140250F10(stats,0x460000,(StatRecord*)record);}
// 0x00000001402870F0
Unit* sub_00000001402870F0(Inventory* inventory,Unit* value,Unit* start){if(!inventory||inventory->signature!=0x1020304)return nullptr;auto grid=sub_0000000140285100(inventory, 0, (const Info*)&g_GridInfo);if(!grid)return nullptr;auto item=grid->first;if(start){while(item&&item!=start)item=Next(item);if(!item)return nullptr;}if(!item)return nullptr;for(;item;item=Next(item)){if(sub_00000001402751B0(item,value)&&Quantity(item)<sub_00000001402726B0(item))return item;}return nullptr;}

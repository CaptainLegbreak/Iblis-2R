struct Unit;
struct ItemLink {char pad[16];Unit* next;};
struct ItemData {char pad[0x9c];unsigned char usage;char pad9d[3];ItemLink extra;};
struct Stats {char pad[0x1c];int flags;char pad20[0xb28];unsigned state;};
struct Unit {int type;unsigned id;char pad8[8];ItemData* itemData;char pad18[0x70];Stats* stats;char pad90[0x12d];unsigned char version;};
struct Inventory {unsigned signature;char pad4[12];Unit* first;};
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Record_14025BCE0 {char pad[0x12e];short type;char pad130[0x17];unsigned char containsItems;char pad148[0x75];unsigned char usage;char tail[2];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
inline Inventory* InventoryOf(Unit* u){return static_cast<Inventory*>(GetPlayerData(u));}
// From Codex Inventory.cpp INVENTORY_GetNextItem_Inline: preserves the source embedded-extra null guard.
inline Unit* Next(Unit* u){if(u->type!=4)return nullptr;auto data=u->itemData;if(!data)return nullptr;auto link=&data->extra;if(!link)return nullptr;return link->next;}
struct Record_14026DAD0 {char pad[0xe6];unsigned char enabled;char tail;};
Record_14026DAD0* sub_000000014026DAD0(unsigned char,int); // 0x000000014026DAD0
inline int ContainsItems(Unit* u){if(!u||u->type!=4)return false;auto r=sub_000000014025BCE0(u->version,u->id);return r?r->containsItems:0;}
inline int ItemType(Unit* u){auto r=sub_000000014025BCE0(u->version,u->id);int result=-1;if(r)result=r->type;return result;}
// 0x0000000140272DF0
bool sub_0000000140272DF0(Unit* u,int type){if(!ContainsItems(u))return false;auto inv=InventoryOf(u);if(!inv||inv->signature!=0x1020304)return false;for(auto item=inv->first;item;item=Next(item)){if(item->type!=4)return false;int itemType=ItemType(item);if(itemType){auto record=sub_000000014026DAD0(item->version,itemType);if(record&&record->enabled){int current=ItemType(item);if(current&&current==type)return true;}}}return false;}


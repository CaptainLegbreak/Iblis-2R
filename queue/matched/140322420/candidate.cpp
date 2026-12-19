#include "D2Assert.h"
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
struct Tables {char pad[0x2d0];int count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed signed state-count view at2D0.
inline bool State(Unit* u){if(!u)return false;switch(u->type){case 0:case 1:case 3:break;default:return false;}auto v=u->version;D2_ASSERT(v>=1&&v<=3);if(g_aDataTables[v].pDataTables->count<=209)return false;auto stats=u->stats;return stats&&stats->flags<0&&(stats->state&0x20000)!=0;}
// 0x0000000140322420
Unit* sub_0000000140322420(Unit* u,int id){if(!State(u))return nullptr;auto inv=InventoryOf(u);if(!inv||inv->signature!=0x1020304)return nullptr;for(auto item=inv->first;item;item=Next(item)){if(static_cast<unsigned>(id)==item->id){auto record=sub_000000014025BCE0(item->version,item->id);if(!record->usage)return nullptr;auto data=item->itemData;if(data->usage==99)return nullptr;++data->usage;return item;}}return nullptr;}


#include <cstring>
// Non-original minimal inventory/node/weapon-slot and unit ID prefixes.
struct Unit{char pad[8];int id;};struct Slots{char pad[0x20];Unit* first;Unit* second;};struct Grid{char pad[0x18];Slots* slots;};struct Inventory{unsigned signature;char pad[0x34];int owner;};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x00000001418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110
int IsA(void*,int); // 0x000000014022CD00
inline Unit* GetSlot(Inventory* inventory,bool second){if(inventory->signature!=0x1020304)return nullptr;auto node=INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);if(!node)return nullptr;auto unit=second?node->slots->second:node->slots->first;if(!unit)return nullptr;if(!IsA(unit,45))return nullptr;return unit;}
// 0x000000014023FC80
Unit* sub_000000014023FC80(Inventory* inventory){if(!inventory||inventory->signature!=0x1020304||inventory->owner==-1)return nullptr;auto second=GetSlot(inventory,true);auto first=GetSlot(inventory,false);/* non-original DWORD equality boundaries preserve observed comparison operand order. */if(second&&memcmp(&second->id,&inventory->owner,4)==0)return first;if(first&&memcmp(&first->id,&inventory->owner,4)==0)return second;return nullptr;}

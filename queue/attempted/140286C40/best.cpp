#include <cstring>
// Non-original minimal inventory/node/weapon-slot and unit ID prefixes.
struct Unit{char pad[8];int id;};struct Slots{char pad[0x20];Unit* first;Unit* second;};struct Grid{char pad[0x18];Slots* slots;};struct Inventory{unsigned signature;char pad[0x34];int owner;};
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* sub_0000000140285100(Inventory*,int,GridInfo*); // 0x0000000140285100
int sub_0000000140273980(void*,int); // 0x0000000140273980
inline Unit* GetSlot(Inventory* inventory,bool second){if(inventory->signature!=0x1020304)return nullptr;auto node=sub_0000000140285100(inventory,0,&g_GridInfo);if(!node)return nullptr;auto unit=second?node->slots->second:node->slots->first;if(!unit)return nullptr;if(!sub_0000000140273980(unit,45))return nullptr;return unit;}
// 0x0000000140286C40
Unit* sub_0000000140286C40(Inventory* inventory){if(!inventory||inventory->signature!=0x1020304||inventory->owner==-1)return nullptr;auto second=GetSlot(inventory,true);auto first=GetSlot(inventory,false);/* non-original DWORD equality boundaries preserve observed comparison operand order. */if(second&&memcmp(&second->id,&inventory->owner,4)==0)return first;if(first&&memcmp(&first->id,&inventory->owner,4)==0)return second;return nullptr;}

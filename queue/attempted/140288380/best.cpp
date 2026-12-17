#include <cstring>
#include <intrin.h>
// Non-original inventory/equipped-slot and item-data prefixes.
struct ItemData{char pad[0x18];unsigned flags;};struct Unit{int type;char pad[0xc];ItemData* data;};struct Slots{char pad[0x20];Unit* first;Unit* second;};struct Grid{char pad[0x18];Slots* slots;};struct Inventory{unsigned signature;int FindEligible(Unit**);};struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* sub_0000000140285100(Inventory*,int,GridInfo*); // 0x0000000140285100
int sub_0000000140273980(void*,int); // 0x0000000140273980
inline Unit* GetSlot(Inventory* inventory,bool second){if(inventory->signature!=0x1020304)return nullptr;auto grid=sub_0000000140285100(inventory,0,&g_GridInfo);if(!grid)return nullptr;return second?grid->slots->second:grid->slots->first;}
inline bool Eligible(Unit* item){if(!item)return false;if(item->type==4&&item->data){/* non-original DWORD mask equality boundaries retain observed full-width AND results; compiler boundary retains second data-pointer reload. */unsigned zero=0,mask=item->data->flags&0x100;if(memcmp(&mask,&zero,4))return false;_ReadWriteBarrier();mask=item->data->flags&0x4000;if(memcmp(&mask,&zero,4))return false;}return sub_0000000140273980(item,51)!=0;}
// 0x0000000140288380
int Inventory::FindEligible(Unit** output){auto inventory=this;if(!inventory)return 0;if(output)*output=nullptr;auto item=GetSlot(inventory,false);if(!Eligible(item)){/* non-original compiler boundary retains native independent inventory revalidation. */_ReadWriteBarrier();item=GetSlot(inventory,true);if(!Eligible(item))return 0;}if(output)*output=item;return 1;}

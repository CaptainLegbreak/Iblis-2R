#include <cstring>
struct Inventory{unsigned signature;char pad[0x34];int nItemId;char pad2[4];void* cursor;};
struct ItemData{char pad[0x18];unsigned flags;char pad2[0x38];unsigned char body;};
struct Unit{int type;int kind;int id;char pad[4];ItemData* data;};
struct Grid{char pad[0x18];Unit** slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x141995918
Grid* sub_0000000140285100(Inventory*,int,GridInfo*); // 0x140285100
int sub_0000000140273980(void*,int); // 0x140273980
__forceinline Unit* Candidate(Inventory* inventory,int slot){if(inventory->signature!=0x1020304)return nullptr;auto grid=sub_0000000140285100(inventory,0,&g_GridInfo);if(!grid)return nullptr;return grid->slots[slot];}
// non-original: DWORD comparison boundary preserves the observed full-width masked flag values.
inline bool Flag(Unit* item,unsigned mask){if(!item||item->type!=4||!item->data)return false;unsigned value=item->data->flags&mask;unsigned zero=0;return memcmp(&value,&zero,4)!=0;}
inline int CanEquip(Unit* item){if(!item)return 0;return !Flag(item,0x100)&&!Flag(item,0x4000);}
inline unsigned char Body(Unit* unit){if(unit->type!=4)return 0;if(!unit->data)return 0;return unit->data->body;}
// Adapted from D2MOO INVENTORY_UpdateWeaponGUIDOnRemoval0063D2B0, with the retail inlined signature/body-slot/itemflags accessors.
// 0x140288930
void sub_0000000140288930(Inventory* inventory,Unit* item){if(!inventory||!item||item->type!=4||!sub_0000000140273980(item,45))return;if(inventory->signature==0x1020304){if(item->type!=4)return;if(inventory->nItemId==item->id)inventory->nItemId=-1;}Unit* other;unsigned char body=Body(item);if(body==4)other=Candidate(inventory,5);else if(body==5)other=Candidate(inventory,4);else return;if(other&&CanEquip(other)){if(inventory->signature==0x1020304&&other->type==4)inventory->nItemId=other->id;}}

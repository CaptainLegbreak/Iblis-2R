// Non-original partial unit/item-node views for equipment refresh.
struct ItemData{char pad[0xa0];void* owner;char p[0x11];unsigned char page;};
struct Unit{int type;char pad[0xc];ItemData* data;};
void* GetPlayerData(Unit*); // 0x000000014027D6D0
unsigned sub_0000000140275840(Unit*,Unit*,int); // 0x0000000140275840
void sub_00000001402D43D0(Unit*,unsigned); // 0x00000001402D43D0
void sub_00000001402D4690(Unit*,Unit*,int); // 0x00000001402D4690
inline void* Link(Unit* item){if(item->type!=4)return nullptr;if(!item->data)return nullptr;return (char*)item->data+0xa0;}
inline unsigned Mask(Unit* player,Unit* item,void* inventory){auto link=Link(item);if(link&&inventory==*(void**)link&&item->data->page==3)return sub_0000000140275840(player,item,1);return 0;}
// 0x00000001402D4920
int sub_00000001402D4920(Unit* player,Unit* item,int flag,int force){if(!player||!item||item->type!=4)return 0;auto inventory=GetPlayerData(player);if(!inventory)return 0;unsigned mask=Mask(player,item,inventory);if(force||!flag)sub_00000001402D43D0(item,mask);sub_00000001402D4690(player,item,flag);return 1;}

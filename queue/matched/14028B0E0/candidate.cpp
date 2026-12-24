// Non-original partial unit/item-node views for equipment refresh.
struct ItemData{char pad[0xa0];void* owner;char p[0x11];unsigned char page;};
struct Unit{int type;char pad[0xc];ItemData* data;};
void* GetPlayerData(Unit*); // 0x0000000140236970
unsigned sub_000000014022EB70(Unit*,Unit*,int); // 0x000000014022EB70
void sub_000000014028AB90(Unit*,unsigned); // 0x000000014028AB90
void sub_000000014028AE50(Unit*,Unit*,int); // 0x000000014028AE50
inline void* Link(Unit* item){if(item->type!=4)return nullptr;if(!item->data)return nullptr;return (char*)item->data+0xa0;}
inline unsigned Mask(Unit* player,Unit* item,void* inventory){auto link=Link(item);if(link&&inventory==*(void**)link&&item->data->page==3)return sub_000000014022EB70(player,item,1);return 0;}
// 0x000000014028B0E0
int sub_000000014028B0E0(Unit* player,Unit* item,int flag,int force){if(!player||!item||item->type!=4)return 0;auto inventory=GetPlayerData(player);if(!inventory)return 0;unsigned mask=Mask(player,item,inventory);if(force||!flag)sub_000000014028AB90(item,mask);sub_000000014028AE50(player,item,flag);return 1;}

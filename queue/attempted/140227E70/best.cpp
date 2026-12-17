// Non-original partial inventory/UI prefix views; protected player resolver remains an external call only.
struct ItemData{char pad[0x55];unsigned char page;};struct Unit{int type;char pad[0xc];ItemData* data;};struct Inventory{unsigned magic;char p[0xc];Unit* first;};struct Manager_C84210;struct UI;
struct UIVtable{void* slots[3];void(*Refresh)(UI*);};struct UI{UIVtable* vtable;};
extern int g_PlayerIndex; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
Manager_C84210* sub_0000000140C84210(); // 0x0000000140C84210
UI* sub_00000001401448F0(void*); // 0x00000001401448F0
void* GetPlayerData(Unit*); // 0x000000014027D6D0
void* sub_0000000140228CC0(void*); // 0x0000000140228CC0
void sub_0000000140C99B90(void*,Unit*,Unit*); // 0x0000000140C99B90
inline Unit* First(Unit* player){auto inventory=(Inventory*)GetPlayerData(player);if(!inventory||inventory->magic!=0x1020304)return nullptr;return inventory->first;}
// 0x0000000140227E70
void sub_0000000140227E70(){auto player=sub_0000000140073B10(g_PlayerIndex);if(!player)return;auto manager=sub_0000000140C84210();auto ui=sub_00000001401448F0((char*)manager+0x17f8);auto service=(char*)ui+0x28;ui->vtable->Refresh(ui);// Non-original explicit type snapshot refreshes after the callback and preserves the full DWORD value.
for(auto item=First(player);item;){int type=item->type;if(type!=4)break;if(item->data){if(item->data->page==3){sub_0000000140C99B90(sub_0000000140228CC0(service),player,item);type=item->type;}if(type!=4)break;}auto data=item->data;if(!data)break;auto link=(char*)data+0xa0;if(!link)break;item=*(Unit**)(link+0x10);}}


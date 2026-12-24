// Non-original partial inventory/UI prefix views; protected player resolver remains an external call only.
struct ItemData{char pad[0x55];unsigned char page;};struct Unit{int type;char pad[0xc];ItemData* data;};struct Inventory{unsigned magic;char p[0xc];Unit* first;};struct Manager_C84210;struct UI;
struct UIVtable{void* slots[3];void(*Refresh)(UI*);};struct UI{UIVtable* vtable;};
extern int g_PlayerIndex; // 0x0000000141DD2314
Unit* sub_000000014006B290(int); // 0x000000014006B290
Manager_C84210* sub_0000000140C088E0(); // 0x0000000140C088E0
UI* sub_000000014011F4F0(void*); // 0x000000014011F4F0
void* GetPlayerData(Unit*); // 0x0000000140236970
void* sub_00000001401E4CB0(void*); // 0x00000001401E4CB0
void sub_0000000140C1E090(void*,Unit*,Unit*); // 0x0000000140C1E090
inline Unit* First(Unit* player){auto inventory=(Inventory*)GetPlayerData(player);if(!inventory||inventory->magic!=0x1020304)return nullptr;return inventory->first;}
// 0x00000001401E3EB0
void sub_00000001401E3EB0(){auto player=sub_000000014006B290(g_PlayerIndex);if(!player)return;auto manager=sub_0000000140C088E0();auto ui=sub_000000014011F4F0((char*)manager+0x17f8);auto service=(char*)ui+0x28;ui->vtable->Refresh(ui);// Non-original explicit type snapshot refreshes after the callback and preserves the full DWORD value.
for(auto item=First(player);item;){int type=item->type;if(type!=4)break;if(item->data){if(item->data->page==3){sub_0000000140C1E090(sub_00000001401E4CB0(service),player,item);type=item->type;}if(type!=4)break;}auto data=item->data;if(!data)break;auto link=(char*)data+0xa0;if(!link)break;item=*(Unit**)(link+0x10);}}


struct Unit_14027D6D0;
struct Inventory;
struct ItemRecord310AE0 {char p0[0x1C];int flag;char p20[0xC0];void* data;};
struct ItemData310AE0 {char p0[0x78];ItemRecord310AE0* record;};
struct Unit {char p0[0x88];ItemData310AE0* item;};
void* sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
Unit* sub_0000000140286B70(Inventory*); // 0x0000000140286B70
Unit* sub_0000000140286C40(Inventory*); // 0x0000000140286C40
void sub_0000000140254D30(void* ,Unit*,int); // 0x0000000140254D30
__forceinline bool Qualifies(Unit* u){return u && u->item && u->item->record && u->item->record->flag<0 && u->item->record->data;}
// 0x0000000140310AE0
void sub_0000000140310AE0(Unit_14027D6D0* owner,int enabled){
 if(enabled){auto first=sub_0000000140286B70((Inventory*)sub_000000014027D6D0(owner));if(first){auto item=first->item;if(item){auto record=item->record;if(record && record->flag<0 && record->data)sub_0000000140254D30(owner,first,true);}}auto value = (Inventory*)sub_000000014027D6D0(owner);
auto second=sub_0000000140286C40(value);if(second && second!=first && Qualifies(second))sub_0000000140254D30(owner,second,false);}
}




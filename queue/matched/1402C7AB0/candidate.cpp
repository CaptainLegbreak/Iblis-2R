struct Unit_140236970;
struct Inventory;
struct ItemRecord310AE0 {char p0[0x1C];int flag;char p20[0x80];void* data;};
struct ItemData310AE0 {char p0[0x78];ItemRecord310AE0* record;};
struct Unit {char p0[0x88];ItemData310AE0* item;};
void* sub_0000000140236970(Unit_140236970*); // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory*); // 0x000000014023FBB0
Unit* sub_000000014023FC80(Inventory*); // 0x000000014023FC80
void sub_000000014020EEF0(void* ,Unit*,int); // 0x000000014020EEF0
__forceinline bool Qualifies(Unit* u){return u && u->item && u->item->record && u->item->record->flag<0 && u->item->record->data;}
// 0x00000001402C7AB0
void sub_00000001402C7AB0(Unit_140236970* owner,int enabled){
 if(enabled){auto first=sub_000000014023FBB0((Inventory*)sub_0000000140236970(owner));if(first){auto item=first->item;if(item){auto record=item->record;if(record && record->flag<0 && record->data)sub_000000014020EEF0(owner,first,true);}}auto value = (Inventory*)sub_0000000140236970(owner);
auto second=sub_000000014023FC80(value);if(second && second!=first && Qualifies(second))sub_000000014020EEF0(owner,second,false);}
}

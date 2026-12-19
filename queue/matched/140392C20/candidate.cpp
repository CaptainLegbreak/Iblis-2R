#include "D2Assert.h"
struct Game_14041B130;struct Inventory;
struct ItemLinks{Inventory* owner;};struct ItemData{char pad[0xa0];ItemLinks links;};
struct D2UnitStrc{int type;char pad[12];ItemData* data;};struct Unit;
struct Inventory{unsigned signature;char pad[0x3c];D2UnitStrc* cursor;};struct D2Object140285EC0Strc;
void* sub_0000000140285EC0(D2Object140285EC0Strc*); // 0x140285EC0
void sub_0000000140284D40(Unit*); // 0x140284D40
void sub_00000001403757F0(Game_14041B130*,D2UnitStrc*); // 0x1403757F0
// non-original: reconstructed membership predicate keeps the observed type/data/link guards explicit.
inline bool Owned(D2UnitStrc* item,Inventory* inventory){if(item->type!=4)return false;if(!item->data)return false;auto links=&item->data->links;if(!links)return false;return links->owner==inventory;}
inline D2UnitStrc* Cursor(Inventory* inventory){if(inventory->signature!=0x1020304)return nullptr;return inventory->cursor;}
// non-original: equivalent established Unit/Inventory prefix-view casts adapt the older canonical opaque declaration names.
// 0x140392C20
void sub_0000000140392C20(Game_14041B130* game,Inventory* inventory){if(!inventory)return;auto item=Cursor(inventory);if(item){D2_ASSERT(Owned(item,inventory));sub_0000000140284D40(reinterpret_cast<Unit*>(item));sub_00000001403757F0(game,item);}for(item=static_cast<D2UnitStrc*>(sub_0000000140285EC0(reinterpret_cast<D2Object140285EC0Strc*>(inventory)));item;item=static_cast<D2UnitStrc*>(sub_0000000140285EC0(reinterpret_cast<D2Object140285EC0Strc*>(inventory)))){D2_ASSERT(Owned(item,inventory));sub_0000000140284D40(reinterpret_cast<Unit*>(item));sub_00000001403757F0(game,item);}}

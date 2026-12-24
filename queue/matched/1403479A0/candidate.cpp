#include "D2Assert.h"
struct D2GameStrc;struct Inventory;
struct ItemLinks{Inventory* owner;};struct ItemData{char pad[0xa0];ItemLinks links;};
struct D2UnitStrc{int type;char pad[12];ItemData* data;};struct Unit;
struct Inventory{unsigned signature;char pad[0x3c];D2UnitStrc* cursor;};struct D2Object14023EF00Strc;
void* sub_000000014023EF00(D2Object14023EF00Strc*); // 0x14023EF00
void sub_000000014023DD50(Unit*); // 0x14023DD50
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
// non-original: reconstructed membership predicate keeps the observed type/data/link guards explicit.
inline bool Owned(D2UnitStrc* item,Inventory* inventory){if(item->type!=4)return false;if(!item->data)return false;auto links=&item->data->links;if(!links)return false;return links->owner==inventory;}
inline D2UnitStrc* Cursor(Inventory* inventory){if(inventory->signature!=0x1020304)return nullptr;return inventory->cursor;}
// non-original: equivalent established Unit/Inventory prefix-view casts adapt the older canonical opaque declaration names.
// 0x1403479A0
void sub_00000001403479A0(D2GameStrc* game,Inventory* inventory){if(!inventory)return;auto item=Cursor(inventory);if(item){D2_ASSERT(Owned(item,inventory));sub_000000014023DD50(reinterpret_cast<Unit*>(item));Remove(game, item);}for(item=static_cast<D2UnitStrc*>(sub_000000014023EF00(reinterpret_cast<D2Object14023EF00Strc*>(inventory)));item;item=static_cast<D2UnitStrc*>(sub_000000014023EF00(reinterpret_cast<D2Object14023EF00Strc*>(inventory)))){D2_ASSERT(Owned(item,inventory));sub_000000014023DD50(reinterpret_cast<Unit*>(item));Remove(game, item);}}

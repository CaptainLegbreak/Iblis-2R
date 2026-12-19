#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct ItemLinks {void* pOwner;};
struct ItemData {char pad00[0xa0];ItemLinks links;};
struct D2UnitStrc {int dwUnitType;char pad04[0xc];ItemData* pItemData;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct Game_14041B130;struct Unit_14041B130;
void sub_000000014032D250(Game_14041B130*,Unit_14041B130*,Unit_14041B130*); // 0x000000014032D250
void sub_0000000140378EF0(Game_14041B130*,void(*)(Game_14041B130*,Unit_14041B130*,Unit_14041B130*),Unit_14041B130*); // 0x0000000140378EF0
void sub_00000001403757F0(Game_14041B130*,D2UnitStrc*); // 0x00000001403757F0
inline ItemLinks* GetItemLinks(D2UnitStrc* item){if(!item->pItemData)return nullptr;return &item->pItemData->links;}
inline bool IsUnowned(D2UnitStrc* item){if(!item->pItemData)return true;auto links=&item->pItemData->links;if(!links)return true;return !links->pOwner;}
// The item must be outside a room and unowned before callbacks/removal.
// 0x000000014032D2F0
void sub_000000014032D2F0(Game_14041B130* game,D2UnitStrc* item){
 D2_ASSERT(!UNITS_GetRoom(item));
 D2_ASSERT(item&&item->dwUnitType==4);
 D2_ASSERT(IsUnowned(item));
 sub_0000000140378EF0(game,sub_000000014032D250,reinterpret_cast<Unit_14041B130*>(item));
 sub_00000001403757F0(game,item);
}

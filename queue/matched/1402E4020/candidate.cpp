#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct ItemLinks {void* pOwner;};
struct ItemData {char pad00[0xa0];ItemLinks links;};
struct D2UnitStrc {int dwUnitType;char pad04[0xc];ItemData* pItemData;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
struct D2GameStrc;struct Unit_1403C2B40;
void sub_00000001402E3F80(D2GameStrc*,Unit_1403C2B40*,Unit_1403C2B40*); // 0x00000001402E3F80
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_000000014032D800(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x000000014032D800
void Remove(D2GameStrc*,D2UnitStrc*); // 0x000000014032A3A0
inline ItemLinks* GetItemLinks(D2UnitStrc* item){if(!item->pItemData)return nullptr;return &item->pItemData->links;}
inline bool IsUnowned(D2UnitStrc* item){if(!item->pItemData)return true;auto links=&item->pItemData->links;if(!links)return true;return !links->pOwner;}
// The item must be outside a room and unowned before callbacks/removal.
// 0x00000001402E4020
void sub_00000001402E4020(D2GameStrc* game,D2UnitStrc* item){
 D2_ASSERT(!UNITS_GetRoom(item));
 D2_ASSERT(item&&item->dwUnitType==4);
 D2_ASSERT(IsUnowned(item));
 sub_000000014032D800(game, reinterpret_cast<void(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_00000001402E3F80), (void*)(reinterpret_cast<Unit_1403C2B40*>(item)));
 Remove(game,item);
}

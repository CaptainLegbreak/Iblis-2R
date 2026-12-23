#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct ItemLinks {void* pOwner;};
struct ItemData {char pad00[0xa0];ItemLinks links;};
struct D2UnitStrc {int dwUnitType;char pad04[0xc];ItemData* pItemData;};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
struct D2GameStrc;struct Unit_14041B130;
void sub_000000014032D250(D2GameStrc*,Unit_14041B130*,Unit_14041B130*); // 0x000000014032D250
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_0000000140378EF0(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x0000000140378EF0
void Remove(D2GameStrc*,D2UnitStrc*); // 0x00000001403757F0
inline ItemLinks* GetItemLinks(D2UnitStrc* item){if(!item->pItemData)return nullptr;return &item->pItemData->links;}
inline bool IsUnowned(D2UnitStrc* item){if(!item->pItemData)return true;auto links=&item->pItemData->links;if(!links)return true;return !links->pOwner;}
// The item must be outside a room and unowned before callbacks/removal.
// 0x000000014032D2F0
void sub_000000014032D2F0(D2GameStrc* game,D2UnitStrc* item){
 D2_ASSERT(!UNITS_GetRoom(item));
 D2_ASSERT(item&&item->dwUnitType==4);
 D2_ASSERT(IsUnowned(item));
 sub_0000000140378EF0(game, reinterpret_cast<void(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_000000014032D250), (void*)(reinterpret_cast<Unit_14041B130*>(item)));
 Remove(game,item);
}

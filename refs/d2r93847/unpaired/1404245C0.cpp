// 0x00000001404245C0  Source/D2Game/Player/Player.cpp
// Adapted from Iblis-Codex's PLAYER_PlaceCorpse (1.14d, Source/D2Game/Player/Player.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct D2InventoryStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

void COLLISION_GetFreeCoordinatesEx(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, int nArg);   // 0x0000000140363370
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140380D90(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140380D90
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014034E500(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E500
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140388BA0(D2InventoryStrc* pInventory);   // 0x0000000140388BA0
void sub_0000000140476FC0(D2GameStrc* pGame, int nIndex, int nPlayerGUID, int nArg);   // 0x0000000140476FC0

// 0x00000001404245C0
void PLAYER_PlaceCorpse(D2GameStrc* pGame, D2ActiveRoomStrc* hRoom, int nPlayerGUID, D2CoordStrc* pCoord)
{
#line 600 "D2Game\\src\\Player\\Player.cpp"
    D2_ASSERT(hRoom);
    COLLISION_GetFreeCoordinatesEx(hRoom, pCoord, 2, 0x9C19, 4);

    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, nPlayerGUID);
#line 605 "D2Game\\src\\Player\\Player.cpp"
    D2_ASSERT(pPlayer);
    if (!pPlayer)
    {
        return;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pPlayer);
    sub_0000000140380D90(pPath, pPlayer, hRoom, pCoord->nX, pCoord->nY);
    sub_000000014034EE20(pPlayer, 1);
    UNITS_ChangeAnimMode(pPlayer, 0x11);
    sub_000000014034E5A0(pPlayer, 0);
    STATES_ToggleState(pPlayer, 7, 1);
    sub_000000014034E500(pPlayer, 1);
    EVENT_DeleteEvent(pGame, pPlayer, 3, 0);
    EVENT_DeleteEvent(pGame, pPlayer, 4, 0);
    EVENT_DeleteEvent(pGame, pPlayer, 6, 0);

#line 624 "D2Game\\src\\Player\\Player.cpp"
    const int nIndex = sub_0000000140388BA0(UNITS_GetInventory(pPlayer, __FILE__, __LINE__));
    if (nIndex != -1)
    {
        sub_0000000140476FC0(pGame, nIndex, nPlayerGUID, 1);
    }
}

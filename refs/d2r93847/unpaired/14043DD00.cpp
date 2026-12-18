// 0x000000014043DD00  Source/D2Game/Items/Items.cpp
// Adapted from Iblis-Codex's D2GAME_DropItem (1.14d, Source/D2Game/Items/Items.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2ItemDataStrc
{
    char _unk0x00[0x30];
    int dwActionStamp;                               // +0x30
};

struct D2UnitStrc
{
    char _unk0x00[0x124];
    unsigned int dwFlags0124;                        // +0x124
};

void UNITS_InitializeStaticPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014034D540
void UNITS_BlockCollisionPath(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001403489A0
void UNITROOM_AddUnitToRoom(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014038EBE0
void UNITROOM_RemoveUnitFromUpdateQueue(D2UnitStrc* hUnit);   // 0x000000014038F1A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage);   // 0x000000014036DE20
void sub_000000014034ED80(D2UnitStrc* pUnit, int bSet);   // 0x000000014034ED80
int ITEMS_GetGroundRemovalTime(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014043CA60
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
void sub_000000014034E070(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E070
void sub_0000000140535C60(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x0000000140535C60
void QUESTS_ItemDropped(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001405154E0

// 0x000000014043DD00
void D2GAME_DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    if (!pRoom)
    {
        return;
    }

    UNITS_InitializeStaticPath(pItem, pRoom, nX, nY);
    UNITS_BlockCollisionPath(pItem, pRoom, nX, nY);
    UNITROOM_AddUnitToRoom(pItem, pRoom);
    UNITROOM_RemoveUnitFromUpdateQueue(pItem);
    sub_000000014034EE20(pItem, 1);
    UNITS_ChangeAnimMode(pItem, 3);
    ITEMS_SetInvPage(pItem, 0xFF);
    sub_000000014034ED80(pItem, 1);
    ITEMS_GetItemData(pItem)->dwActionStamp = ITEMS_GetGroundRemovalTime(pGame, pItem);
    sub_000000014034E070(pItem, 1);
    sub_0000000140535C60(pGame, pItem);
    sub_000000014034E070(pItem, 0);
    pItem->dwFlags0124 &= ~0x2000;

    if (pUnit)
    {
        QUESTS_ItemDropped(pGame, pUnit, pItem);
    }
}

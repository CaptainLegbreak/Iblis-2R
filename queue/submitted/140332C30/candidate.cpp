#include "D2Assert.h"

struct D2GameStrc;
struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0xD8 - 0x0C];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0x0E0[0x158 - 0xE0];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2PartyNodeStrc
{
    int nUnitGUID;                          // 0x00
    D2PartyNodeStrc* pNext;                 // 0x08
};
struct D2PartyStrc
{
    unsigned short nPartyId;                // 0x00
    D2PartyNodeStrc* pPartyNodes;              // 0x08
    D2PartyStrc* pNext;                     // 0x10
};
struct D2PartyControlStrc
{
    void* pUnk0x00;                         // 0x00
    D2PartyStrc* pFirst;                    // 0x08
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x5660 - 0x3630];
    D2PartyControlStrc* pPartyControl;      // 0x5660
};
typedef void (*PartyMemberFn)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned short sub_00000001403330E0(D2GameStrc* context, D2UnitStrc* player);   // 0x00000001403330E0
// iblis: differs the same object, seen through the types this unit names
// Its body stands here (non-original): the link knew that it leaves r8 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

__forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
__forceinline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFF;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame || pUnit->dwUnitType != 0)
        return 0xFFFF;
    return sub_00000001403330E0(pGame, pUnit);
}
__forceinline D2PartyStrc* PARTY_Find(D2GameStrc* pGame, unsigned short nPartyId)
{
    D2PartyControlStrc* pControl = pGame->pPartyControl;
    D2_ASSERT(pControl);
    for (D2PartyStrc* pParty = pControl->pFirst; pParty; pParty = pParty->pNext)
        if (pParty->nPartyId == nPartyId)
            return pParty;
    return nullptr;
}
__forceinline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

// Calls a function for a player's party members on the same level, or for the player alone without a party.
// 0x0000000140332C30
void sub_0000000140332C30(D2GameStrc* pGame, D2UnitStrc* pPlayer, PartyMemberFn pfFunction, void* pArg)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
    {
        pfFunction(pGame, pPlayer, pArg);
        return;
    }
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId == 0xFFFF)
    {
        pfFunction(pGame, pPlayer, pArg);
        return;
    }
    D2PartyStrc* pParty = PARTY_Find(pGame, nPartyId);
    if (!pParty)
        return;
    for (D2PartyNodeStrc* pNode = pParty->pPartyNodes; pNode; pNode = pNode->pNext)
    {
        D2UnitStrc* pMember = SUNIT_GetServerUnit(pGame, 0, pNode->nUnitGUID);
        if (!pMember)
            continue;
        D2ActiveRoomStrc* pMemberRoom = UNITS_GetRoom(pMember);
        if (pMemberRoom && DUNGEON_GetLevelIdFromRoom(pMemberRoom) == nLevelId)
            pfFunction(pGame, pMember, pArg);
    }
}

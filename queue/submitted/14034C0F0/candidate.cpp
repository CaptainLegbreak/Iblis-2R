#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2PlayerDataStrc
{
    char p00[0xA4];
    unsigned int nPortalId;                 // 0xA4
};
struct D2DrlgRoomStrc
{
    char p00[0x50];
    unsigned int dwFlags;                   // 0x50
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct Capture_14034C0F0
{
    D2GameStrc** ppGame;                    // 0x00
    D2UnitStrc** ppUnit;                    // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
D2UnitStrc* SUNIT_GetPortalOwner(D2GameStrc* pGame, D2UnitStrc* pPortal);   // 0x0000000140378B50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the game structure goes by one name in this unit
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline unsigned int TakePortalId(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    const unsigned int nId = pPlayer->pPlayerData->nPortalId;
    pPlayer->pPlayerData->nPortalId = -1;
    return nId;
}

inline void ClearPortalFlag(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        pRoom->data->dwFlags &= ~0x400000;
}

// Closes a player's town portal: both portals leave their rooms and are removed.
// 0x000000014034C0F0
void sub_000000014034C0F0(Capture_14034C0F0* p)
{
    D2UnitStrc* pPortal = FindUnit(*p->ppGame, 2, TakePortalId(*p->ppUnit));
    if (!pPortal)
        return;
    D2UnitStrc* pOther = SUNIT_GetPortalOwner(*p->ppGame, pPortal);
    D2_ASSERT(pOther);
    D2_ASSERT(pOther != pPortal);
    ClearPortalFlag(UNITS_GetRoom(pPortal));
    ClearPortalFlag(UNITS_GetRoom(pOther));
    Remove(*p->ppGame, pPortal);
    Remove(*p->ppGame, pOther);
}

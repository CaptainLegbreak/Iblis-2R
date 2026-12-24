// A player starts trading with a townsperson: marks the npc's record busy, refills a gamble window, and when no
// other player near is bound to the npc, refreshes its trade inventory (once it was marked for a refresh); then
// marks the npc for an update and hands the right inventory on.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct PlayerData_140371510
{
    char unk0x00[0xF0];
    D2UnitStrc* pBound;                     // 0xF0
    int nOwnerId;                           // 0xF8
    char unk0xFC[4];
    unsigned char nTradeMode;               // 0x100
    char unk0x101[7];
    D2InventoryStrc* pGambleInventory;      // 0x108
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    PlayerData_140371510* pPlayerData;      // 0x010
    char unk0x018[0x128 - 0x18];
    unsigned int dwFlags128;                // 0x128
    char unk0x12C[0x160 - 0x12C];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x2A8 - 0x168];
    D2UnitStrc* pBoundUnit;                 // 0x2A8, on the bound object
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

// A townsperson's trade record.
struct D2NpcRecordStrc
{
    short nNPC;                             // 0x00
    char p02[2];
    int nUnitGUID;                          // 0x04
    D2InventoryStrc* pInventory;            // 0x08
    char p10[0x20];
    int n30;                                // 0x30
    bool b34;                               // 0x34
    bool b35;                               // 0x35
    char p36[2];
    long long nTime;                        // 0x38
    char p40[0x38];
};
struct NpcSpan
{
    D2NpcRecordStrc* p;                     // 0x00
    unsigned long long n;                   // 0x08
};
struct D2GameStrc
{
    char unk0x00[0x3838];
    NpcSpan tNpcs;                          // 0x3838
};

// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x5];
    unsigned char bMercenaries;             // 0x07
    unsigned char b08;                      // 0x08
    unsigned char b09;                      // 0x09
    unsigned char nMercAct;                 // 0x0A
    char unk0x0B[0x11];
};
extern Row g_00000001418FFAE0[43];   // 0x00000001418FFAE0

struct Owner_14036FA00;
struct Obj_14023DF70;
struct Unit_140329DF0;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140262540(D2UnitStrc* unit);   // 0x0000000140262540
D2InventoryStrc* sub_0000000140329DF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc);   // 0x0000000140329DF0
void sub_00000001403479A0(D2GameStrc* pGame, D2InventoryStrc* pInventory);   // 0x00000001403479A0
Obj_14023DF70* sub_000000014036FA00(Owner_14036FA00* pOwner);   // 0x000000014036FA00
void sub_000000014036FAF0(D2UnitStrc* pNpc, D2NpcRecordStrc* pRecord);   // 0x000000014036FAF0
void sub_0000000140370CD0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc);   // 0x0000000140370CD0
void sub_00000001403712F0(D2UnitStrc* pUnit, D2InventoryStrc* pInventory);   // 0x00000001403712F0
void D2GAME_STORES_FillGamble(D2GameStrc* pGame, D2UnitStrc* pNpc, D2UnitStrc* pPlayer);   // 0x0000000140377040

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

__forceinline D2NpcRecordStrc* SUNITPROXY_GetNpcRecordFromClassId(D2GameStrc* pGame, short nNpc)
{
    D2NpcRecordStrc* pList = pGame->tNpcs.p;
    for (int i = 0; i < pGame->tNpcs.n; ++i)
    {
        if (pList[i].nNPC == nNpc)
            return &pList[i];
    }
    D2_ASSERT(nNpc);
    return nullptr;
}

inline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43; ++i)
    {
        if (pEntry)
            break;
        if (g_00000001418FFAE0[i].id == nNpc)
            pEntry = &g_00000001418FFAE0[static_cast<unsigned int>(i)];
    }
    return pEntry;
}

// Counts the players near the unit that are bound to it.
__forceinline unsigned long long CountBound(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->dwUnitType == 0)
            {
                PlayerData_140371510* pData = p->pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p)
                {
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->dwUnitId;
                    if (pData->nOwnerId == nId)
                        ++nCount;
                }
            }
        }
    }
    return nCount;
}

// 0x0000000140371510
void sub_0000000140371510(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc)
{
    D2NpcRecordStrc* pRecord = SUNITPROXY_GetNpcRecordFromClassId(pGame, UNITS_GetClassId(pNpc));
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    PlayerData_140371510* pPlayerData = pPlayer->pPlayerData;
    pRecord->n30 = 1;
    pRecord->nUnitGUID = UNITS_GetUnitId(pNpc);
    const unsigned char nMode = pPlayerData->nTradeMode;

    Row* pEntry = SUNITNPC_GetTableEntry(UNITS_GetClassId(pNpc));
    if (!pEntry || (!pEntry->b09 && !pEntry->b08))
        return;

    if (nMode == 3)
    {
        sub_00000001403479A0(pGame, pPlayerData->pGambleInventory);
        D2GAME_STORES_FillGamble(pGame, pNpc, pPlayer);
    }

    if (!pRecord->b34)
    {
        sub_0000000140370CD0(pGame, pPlayer, pNpc);
        pRecord->b34 = true;
    }
    else if (CountBound(pNpc) <= 1 && nMode != 3)
    {
        const bool bRefresh = pRecord->b35;
        pRecord->b35 = false;
        if (bRefresh)
        {
            if (pRecord->b34)
            {
                sub_00000001403479A0(pGame, pRecord->pInventory);
                sub_000000014036FA00(reinterpret_cast<Owner_14036FA00*>(pRecord));
                pRecord->b34 = false;
                pRecord->nTime = 0;
                if (pNpc)
                    sub_000000014036FAF0(pNpc, pRecord);
            }
            sub_0000000140370CD0(pGame, pPlayer, pNpc);
            pRecord->b34 = true;
        }
    }

    sub_0000000140262540(pNpc);
    if (pNpc)
    {
        pNpc->dwFlags128 |= 1;
        if (pNpc->dwUnitType == 0)
            pNpc->dwFlags128 |= 2;
    }

    D2InventoryStrc* pInventory;
    if (nMode == 3)
        pInventory = sub_0000000140329DF0(pGame, pPlayer, pNpc);
    else
        pInventory = SUNITPROXY_GetNpcRecordFromClassId(pGame, UNITS_GetClassId(pNpc))->pInventory;
    sub_00000001403712F0(pNpc, pInventory);
}

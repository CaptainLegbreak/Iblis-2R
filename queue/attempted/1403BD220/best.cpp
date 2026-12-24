// A player starts trading with a townsperson: marks the npc's record busy, refills a gamble window, and when no
// other player near is bound to the npc, refreshes its trade inventory (once it was marked for a refresh); then
// marks the npc for an update and hands the right inventory on.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct PlayerData_1403BD220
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
    PlayerData_1403BD220* pPlayerData;      // 0x010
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
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50

struct Owner_1403BB730;
struct Obj_140284F60;
struct Unit_140375240;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0
D2InventoryStrc* sub_0000000140375240(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc);   // 0x0000000140375240
void sub_0000000140392C20(D2GameStrc* pGame, D2InventoryStrc* pInventory);   // 0x0000000140392C20
Obj_140284F60* sub_00000001403BB730(Owner_1403BB730* pOwner);   // 0x00000001403BB730
void sub_00000001403BB820(D2UnitStrc* pNpc, D2NpcRecordStrc* pRecord);   // 0x00000001403BB820
void sub_00000001403BC9E0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc);   // 0x00000001403BC9E0
void sub_00000001403BD000(D2UnitStrc* pUnit, D2InventoryStrc* pInventory);   // 0x00000001403BD000
void D2GAME_STORES_FillGamble(D2GameStrc* pGame, D2UnitStrc* pNpc, D2UnitStrc* pPlayer);   // 0x00000001403C2D10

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
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[static_cast<unsigned int>(i)];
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
                PlayerData_1403BD220* pData = p->pPlayerData;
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

// 0x00000001403BD220
void sub_00000001403BD220(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc)
{
    D2NpcRecordStrc* pRecord = SUNITPROXY_GetNpcRecordFromClassId(pGame, UNITS_GetClassId(pNpc));
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    PlayerData_1403BD220* pPlayerData = pPlayer->pPlayerData;
    pRecord->n30 = 1;
    pRecord->nUnitGUID = UNITS_GetUnitId(pNpc);
    const unsigned char nMode = pPlayerData->nTradeMode;

    Row* pEntry = SUNITNPC_GetTableEntry(UNITS_GetClassId(pNpc));
    if (!pEntry || (!pEntry->b09 && !pEntry->b08))
        return;

    if (nMode == 3)
    {
        sub_0000000140392C20(pGame, pPlayerData->pGambleInventory);
        D2GAME_STORES_FillGamble(pGame, pNpc, pPlayer);
    }

    if (!pRecord->b34)
    {
        sub_00000001403BC9E0(pGame, pPlayer, pNpc);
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
                sub_0000000140392C20(pGame, pRecord->pInventory);
                sub_00000001403BB730(reinterpret_cast<Owner_1403BB730*>(pRecord));
                pRecord->b34 = false;
                pRecord->nTime = 0;
                if (pNpc)
                    sub_00000001403BB820(pNpc, pRecord);
            }
            sub_00000001403BC9E0(pGame, pPlayer, pNpc);
            pRecord->b34 = true;
        }
    }

    sub_00000001402AA2B0(pNpc);
    if (pNpc)
    {
        pNpc->dwFlags128 |= 1;
        if (pNpc->dwUnitType == 0)
            pNpc->dwFlags128 |= 2;
    }

    D2InventoryStrc* pInventory;
    if (nMode == 3)
        pInventory = sub_0000000140375240(pGame, pPlayer, pNpc);
    else
        pInventory = SUNITPROXY_GetNpcRecordFromClassId(pGame, UNITS_GetClassId(pNpc))->pInventory;
    sub_00000001403BD000(pNpc, pInventory);
}

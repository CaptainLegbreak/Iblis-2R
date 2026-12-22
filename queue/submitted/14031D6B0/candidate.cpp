#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2ClientStrc;
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitDataStrc
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char p1C[0xD4];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    int mode;                               // 0x00C
    D2UnitDataStrc* pUnitData;              // 0x010
    char p18[0x70];
    D2StatListStrc* stats;                  // 0x088
    char p90[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct Tables_14031D6B0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_14031D6B0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_0000000140254590(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254590
void sub_0000000140254410(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_0000000140273CC0(D2UnitStrc* pItem);   // 0x0000000140273CC0
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void sub_000000014031E2C0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x000000014031E2C0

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

__forceinline Tables_14031D6B0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (pStats && pStats->nFlags < 0)
                return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        break;
    }
    return 0;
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

inline D2ClientStrc* GetClient(D2UnitStrc* pPlayer)
{
    if (pPlayer->dwUnitType == 0)
        return pPlayer->pUnitData->pClient;
    return nullptr;
}

inline unsigned int CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (!pItem || pItem->dwUnitType != 4 || !pItem->pUnitData)
        return 0;
    return pItem->pUnitData->dwItemFlags & nFlag;
}

// Adds one to an item's stat, up to nMax, and tells its owner's client unless the owner is dead (state 7). Returns
// whether there was room.
// 0x000000014031D6B0
bool sub_000000014031D6B0(D2GameStrc* pGame, D2UnitStrc* pItem, int nStat, int nMax)
{
    const int nValue = sub_0000000140254590(pItem, nStat, 0) + 1;
    if (nValue <= nMax)
    {
        sub_0000000140254410(pItem, nStat, nValue, 0);
        const int nOwnerId = sub_0000000140273CC0(pItem);
        if (nOwnerId != -1)
        {
            D2UnitStrc* pPlayer = FindUnit(pGame, 0, nOwnerId);
            D2_ASSERT(pPlayer);
            if (!CheckState(pPlayer, 7))
            {
                D2ClientStrc* pClient = GetClient(pPlayer);
                D2_ASSERT(pClient);
                sub_000000014035D530(pClient, pItem, nOwnerId, nStat, nValue, 0);
                if (nValue >= 1 && CheckItemFlag(pItem, 0x100))
                    sub_000000014031E2C0(pGame, pPlayer, pItem);
            }
        }
        return true;
    }
    return false;
}

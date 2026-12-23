// D2GAME_NPC_Repair: a smith repairs one item, or everything the player carries when the item id is -1, for the
// price the client was shown; with too little gold for one item it repairs what the gold pays for.
// After Iblis-Codex's D2GAME_NPC_Repair (Source/D2Game/UNIT/SUNITNPC.CPP) and the verified 0x1403C0920.
#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct D2ClientStrc;
struct Owner_14030DF30;
struct Unit_14030DF30;
struct Unit357E70;
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct Target_14035EB80
{
    int nId;
};

struct D2StatListExStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xB10];
    unsigned int StatFlags[1];              // 0xB30
};
struct D2GameStrc
{
    char unk0x000[0x104];
    unsigned char nDifficulty;              // 0x104
    char unk0x105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
    };
    char unk0x18[0x70];
    D2StatListExStrc* stats;                // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory
{
    unsigned signature;                     // 0x00
    char unk0x04[0x3C];
    D2UnitStrc* cursor;                     // 0x40
};
struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
struct Record_14025BCE0
{
    char unk0x000[0x12E];
    short wType;                            // 0x12E
    char unk0x130[0x12];
    unsigned char nStackable;               // 0x142
};
struct ItemTypeRecord
{
    char unk0x00[0x10];
    unsigned char nThrowable;               // 0x10
};
// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    unsigned char bRepair;                  // 0x02
    char unk0x03[0x19];
};
// Tells the player's client what gold it has when a purchase comes to nothing.
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
int sub_0000000140256330(D2UnitStrc* unit);   // 0x0000000140256330
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
ItemTypeRecord* sub_000000014026DAD0(unsigned char nVersion, int nId);   // 0x000000014026DAD0
int ITEMS_IsRepairable(D2UnitStrc* pItem);   // 0x000000014026E220
int sub_0000000140270D30(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nDifficulty, void* pQuestFlags, int nNpcId, int nMode);   // 0x0000000140270D30
int sub_00000001402726B0(D2UnitStrc* item);   // 0x00000001402726B0
int sub_0000000140274E90(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nClassId, int nDifficulty, void* pQuestFlags, void (*pfCallback)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*));   // 0x0000000140274E90
int sub_0000000140275FF0(D2UnitStrc* unit, int* full);   // 0x0000000140275FF0
void* sub_000000014027D6D0(D2UnitStrc* pUnitArg);   // 0x000000014027D6D0
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
bool sub_0000000140321BF0(Unit357E70*, void*, void*, void*, void*, unsigned long long, unsigned long long, bool);   // 0x0000000140321BF0
void sub_000000014035D530(Target_14035EB80* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void sub_000000014035E3C0(Target_14035EB80* pTarget, void* pUnused, unsigned char nValue3, int nValue4, int nValue5, unsigned char nValue6);   // 0x000000014035E3C0
void sub_0000000140357DC0(Holder* pHolder);   // 0x0000000140357DC0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void sub_00000001403BBB50(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pPlayer);   // 0x00000001403BBB50
int sub_00000001403BD5F0(void* pGame, D2UnitStrc* pUnit, int nAmount);   // 0x00000001403BD5F0
void SUNITNPC_RepairItemCallback(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pPlayer);   // 0x00000001403BBB50

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10((StatList*)pStatList, (nStat << 16) + nLayer, pRecord);
}

inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
        {
            D2StatListExStrc* pStatList = pUnit->stats;
            if (pStatList && pStatList->dwFlags < 0)
                return (pStatList->StatFlags[nState >> 5] & (1 << (nState & 31))) != 0;
        }
        break;
    }
    return 0;
}

inline D2UnitStrc* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->cursor;
}

inline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43 && !pEntry; ++i)
    {
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[i];
    }
    return pEntry;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline Target_14035EB80* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline void* QUESTS_GetPlayerQuestRecord(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return sub_000000014030DF30(reinterpret_cast<Owner_14030DF30*>(pGame), reinterpret_cast<Unit_14030DF30*>(pPlayer));
}

inline unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->dwClassId);
        D2_ASSERT(pRecord);
        return pRecord->nStackable;
    }
    return 0;
}

inline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    int nType = -1;
    if (pRecord)
        nType = pRecord->wType;
    return nType;
}

inline int ITEMS_CheckIfThrowable(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        ItemTypeRecord* pRecord = sub_000000014026DAD0(pItem->nItemsTxtVersion, ITEMS_GetItemType(pItem));
        return pRecord ? pRecord->nThrowable : 0;
    }
    return 0;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

struct GoldGuard
{
    Holder t;

    GoldGuard(D2UnitStrc*& pUnit)
    {
        t.ppUnit = &pUnit;
        t.bChanged = true;
    }
    ~GoldGuard() { sub_0000000140357DC0(&t); }
};

__forceinline void D2GAME_NPC_SendGold(D2UnitStrc* const& pPlayer, unsigned char nCode, int nItemId, unsigned char bDone)
{
    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
    Target_14035EB80* pClient = SUNIT_GetClient(pPlayer);
    sub_000000014035E3C0(pClient, nullptr, nCode, nGold, nItemId, bDone);
}

// 0x00000001403C15E0
int D2GAME_NPC_Repair(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, int nItemGUID, void* pContext, unsigned int nCost)
{
    const int nUnitGUID = nItemGUID;
    {
    GoldGuard tGuard(pPlayer);
    if (SUNIT_IsDead(pPlayer) || STATES_CheckState(pPlayer, 54))
        return 1;
    if (INVENTORY_GetCursorItem((Inventory*)sub_000000014027D6D0(pPlayer)))
        return 1;
    if (!pNpc)
        return 1;
    {
    const int nNpcClass = pNpc->dwClassId;
    Row* pEntry = SUNITNPC_GetTableEntry(nNpcClass);
    if (!pEntry || !pEntry->bRepair)
        return 1;
    }

    if (nUnitGUID == -1)
    {
        if (nCost != sub_0000000140274E90(pGame, pPlayer, pNpc->dwClassId, pGame->nDifficulty, QUESTS_GetPlayerQuestRecord(pGame, pPlayer), nullptr))
            return 1;

        const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
        const int nStash = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
        tGuard.t.bChanged = false;
        if (nGold >= 0 && nStash >= 0 && 0x7FFFFFFF - nGold >= nStash && static_cast<unsigned int>(nGold + nStash) >= nCost)
        {
            if (nCost)
            {
                const int bPaid = sub_00000001403BD5F0(nullptr, pPlayer, nCost);
                D2_ASSERT(bPaid);
                sub_0000000140274E90(pGame, pPlayer, pNpc->dwClassId, pGame->nDifficulty, QUESTS_GetPlayerQuestRecord(pGame, pPlayer), SUNITNPC_RepairItemCallback);
            }
            D2GAME_NPC_SendGold(pPlayer, 2, -1, 1);
            return 0;
        }
        D2GAME_NPC_SendGold(pPlayer, 12, -1, 0);
        return 1;
    }

    if (!nCost)
    {
        tGuard.t.bChanged = false;
        D2GAME_NPC_SendGold(pPlayer, 12, -1, 0);
        return 1;
    }

    {
    if (!sub_0000000140321BF0(reinterpret_cast<Unit357E70*>(pPlayer), pContext, nullptr, &nItemGUID, nullptr, 1, 0, false))
        return 1;
    }

    {
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nUnitGUID);
    if (!ITEMS_IsRepairable(pItem))
        return 1;

    const int nMaxDurability = sub_0000000140256330(pItem);
    const int nDurability = STATLIST_UnitGetStatValue(pItem, 72, 0);
    if (nDurability < 0 || nMaxDurability < 0 || nDurability > nMaxDurability)
        return 1;

    if (!ITEMS_CheckIfStackable(pItem) || !ITEMS_CheckIfThrowable(pItem) || STATLIST_UnitGetStatValue(pItem, 70, 0) >= sub_00000001402726B0(pItem))
    {
        int bHasChargedSkills;
        if (!sub_0000000140275FF0(pItem, &bHasChargedSkills) || bHasChargedSkills)
        {
            if (nMaxDurability <= 0 || nDurability >= nMaxDurability)
                return 1;
        }
    }

    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
    const int nStash = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
    if (nGold < 0 || nStash < 0 || 0x7FFFFFFF - nGold < nStash)
        return 1;

    const int nNpcId = pNpc->dwClassId;
    const unsigned int nTransactionCost = sub_0000000140270D30(pPlayer, pItem, pGame->nDifficulty, QUESTS_GetPlayerQuestRecord(pGame, pPlayer), nNpcId, 3);
    if (static_cast<unsigned int>(nGold + nStash) >= nTransactionCost)
    {
        if (nTransactionCost != nCost)
            return 1;

        tGuard.t.bChanged = false;
        const int bPaid = sub_00000001403BD5F0(nullptr, pPlayer, nCost);
        D2_ASSERT(bPaid);
        sub_00000001403BBB50(pGame, pItem, pPlayer);
        D2GAME_NPC_SendGold(pPlayer, 2, -1, 1);
        return 0;
    }

    tGuard.t.bChanged = false;
    if (nCost == nGold && !ITEMS_CheckItemFlag(pItem, 0x100) && nGold > 0 && nMaxDurability > nDurability)
    {
        const long long nDivisor = (static_cast<long long>(nTransactionCost) << 10) / (nMaxDurability - nDurability);
        if (nDivisor < static_cast<long long>(nGold) << 10 && nDivisor > 0)
        {
            const int nRepairDurability = static_cast<int>((static_cast<long long>(nGold) << 10) / nDivisor);
            if (nRepairDurability)
            {
                const int bPaid = sub_00000001403BD5F0(nullptr, pPlayer, nCost);
                D2_ASSERT(bPaid);
                int nNewDurability = nRepairDurability + nDurability;
                if (nMaxDurability < nNewDurability)
                    nNewDurability = nMaxDurability;

                Target_14035EB80* pClient = SUNIT_GetClient(pPlayer);
                STATLIST_SetUnitStat(pItem, 72, nNewDurability, 0);
                if (pClient)
                    sub_000000014035D530(pClient, pItem, 1, 72, nNewDurability, 0);

                D2GAME_NPC_SendGold(pPlayer, 2, -1, 1);
                return 0;
            }
        }
    }
    D2GAME_NPC_SendGold(pPlayer, 12, -1, 0);
    return 1;
    }
    }
}

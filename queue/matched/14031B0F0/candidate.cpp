#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct StatList;
struct StatRecord;
struct D2QuestDataStrc;
struct D2UnitStrc;

struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;                // 0x00
};

struct D2GameStrc
{
    char unk0x0000[0x104];
    uint8_t nSlot;                          // 0x0104  the difficulty
    char unk0x0105;
    uint8_t nItemsTxtVersion;               // 0x0106
    char unk0x0107[0x21D8 - 0x107];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    int nEventType;                             // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* pUnused0x20;                      // 0x20
    void* pUnused0x28;                      // 0x28
    void* pUnused0x30;                      // 0x30
    void* pUnused0x38;                      // 0x38
};

typedef void (*QuestCallback)(D2QuestDataStrc* pQuest, D2QuestArgStrc* pArg);

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x004[0x270 - 4];
    QuestCallback apfCallbacks[15];           // 0x270
    char unk0x2E8[0x28];
    D2QuestDataStrc* next;                  // 0x310
};

struct D2ItemNodeStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};

struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemNodeStrc tExtraData;                   // 0xA0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[8];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x90];
    uint8_t tableIndex;                     // 0x1BD
};

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x0C];
    D2UnitStrc* pFirstItem;                 // 0x10
};

struct D2ItemsTxt
{
    char unk0x000[0x13A];
    uint8_t nQuest;                         // 0x13A
    uint8_t nQuestDiffCheck;                // 0x13B
    char unk0x13C[0x1C0 - 0x13C];
};

struct D2DataTablesStrc
{
    char unk0x0000[0x15A0];
    D2ItemsTxt* pItemsTxt;                  // 0x15C0
    unsigned int nItemsTxtRecordCount;      // 0x15C8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline D2DataTablesStrc* GetTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ItemsTxt* GetItemsTxtRecord(uint8_t nVersion, unsigned int nId)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nId >= pTables->nItemsTxtRecordCount)
        return nullptr;
    return &pTables->pItemsTxt[nId];
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) + nLayer, pRecord);
}

inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pFirstItem;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_UnitIsItem(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 ? pItem : nullptr;
}

inline D2ItemNodeStrc* ITEMS_GetExtraData(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtraData;
    return nullptr;
}

inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    D2ItemNodeStrc* pNode = ITEMS_GetExtraData(pItem);
    return pNode ? pNode->pNextItem : nullptr;
}

inline D2QuestDataStrc* QUESTS_GetFirst(D2GameStrc* pGame)
{
    return pGame->pQuestControl ? pGame->pQuestControl->pFirst : nullptr;
}

inline D2QuestDataStrc* QUESTS_GetQuest(D2GameStrc* pGame, int nQuest)
{
    D2_ASSERT(nQuest >= 0);
    for (D2QuestDataStrc* p = QUESTS_GetFirst(pGame); p; p = p->next)
        if (p->id == nQuest)
            return p;
    return nullptr;
}

inline void QUESTS_Run(D2QuestArgStrc* pArg)
{
    D2QuestDataStrc* pNext;
    D2QuestDataStrc* p = QUESTS_GetFirst(pArg->pGame);
    if (p) do
    {
        if (p->apfCallbacks[pArg->nEventType])
            p->apfCallbacks[pArg->nEventType](p, pArg);
        pNext = p->next;
        p = pNext;
    } while (pNext);
}

// Tells the quests about a player: first each quest whose item the player carries, then every quest.
// 0x000000014031B0F0
void sub_000000014031B0F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2QuestArgStrc tArg;
    tArg.pGame = pGame;
    tArg.nEventType = 9;
    tArg.pPlayer = pPlayer;
    D2UnitStrc* pNext;
    for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(static_cast<D2InventoryStrc*>(sub_0000000140236970(reinterpret_cast<Unit*>(pPlayer)))); pItem; pItem = pNext)
    {
        int nClassId;
        if (pItem->dwUnitType != 4)
        {
            nClassId = -1;
            pItem = nullptr;
            pNext = nullptr;
        }
        else
        {
            pNext = INVENTORY_GetNextItem(pItem);
            nClassId = pItem->dwClassId;
        }
        D2ItemsTxt* pRecord = GetItemsTxtRecord(pGame->nItemsTxtVersion, nClassId);
        if (!pRecord || !pRecord->nQuest)
            continue;
        if (pRecord->nQuestDiffCheck && STATLIST_UnitGetStatValue(pItem, 356, 0) != pGame->nSlot)
            continue;
        D2QuestDataStrc* pQuest = QUESTS_GetQuest(pGame, pRecord->nQuest - 1);
        tArg.pTarget = pItem;
        if (pQuest && pQuest->apfCallbacks[9])
            pQuest->apfCallbacks[9](pQuest, &tArg);
    }
    tArg.nEventType = 10;
    QUESTS_Run(&tArg);
}

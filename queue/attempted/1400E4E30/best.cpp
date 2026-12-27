#include "D2Assert.h"

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[8];              // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x4];
    int id;                                 // 0x008
    char unk0x00C[0x88 - 0x0C];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
struct StashNode_1400E4E30
{
    StashNode_1400E4E30* pNext;             // 0x00
};
struct Inventory_1400E4E30
{
    int dwDebugMagicTag;                    // 0x00
    char unk0x04[0x44];
    int nLinkUnitId;                        // 0x48
    char unk0x4C[0x1C];
    StashNode_1400E4E30* pFirstStash;       // 0x68
    StashNode_1400E4E30* pLastStash;        // 0x70
    int nSharedStashProxies;                // 0x78
};
Inventory_1400E4E30* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void* sub_000000014023E650(Inventory_1400E4E30* pInventory, int nUnitId, int nTab, unsigned char nFirst, unsigned char nSecond, unsigned char nType);   // 0x000000014023E650
#pragma pack(push, 1)
struct Packet_1400E4E30
{
    unsigned char nHeader;                  // 0x00
    int nPlayerId;                          // 0x01
    int nProxyId;                           // 0x05
    char unk0x09[0x8];
    unsigned char n11;                      // 0x11
    char unk0x12;
    int n13;                                // 0x13
    unsigned char eType;                    // 0x17
};
#pragma pack(pop)

inline D2UnitStrc* CUNIT_GetUnit(unsigned int nId, int nType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType);
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int DATATBLS_GetStatesTxtRecordCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount;
}

inline int STATLIST_CheckStateBit(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31));
    return 0;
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
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetStatesTxtRecordCount(pUnit->nItemsTxtVersion))
        return 0;
    return STATLIST_CheckStateBit(pUnit, nState);
}

__forceinline unsigned int INVENTORY_GetLinkUnitId(Inventory_1400E4E30* pInventory)
{
    if (!pInventory)
        return -1;
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return -1;
    return pInventory->nLinkUnitId;
}
inline void INVENTORY_SetLinkUnitId(Inventory_1400E4E30* pInventory, int nUnitId)
{
    if (!pInventory)
        return;
    if (pInventory->dwDebugMagicTag != 0x1020304)
        return;
    pInventory->nLinkUnitId = nUnitId;
}
inline int INVENTORY_GetNumSharedStashProxies(Inventory_1400E4E30* pInventory) { return pInventory->nSharedStashProxies; }
inline int UNITS_GetUnitId(D2UnitStrc* pUnit) { return pUnit->id; }

// The server's message that a shared stash tab belongs to the player: links the stash's unit to the player's inventory.
// 0x00000001400E4E30
void Handle_SCMD_UNITLINKSHAREDSTASH(Packet_1400E4E30* pPacket)
{
    D2UnitStrc* pPlayer = CUNIT_GetUnit(pPacket->nPlayerId, 0);
    D2UnitStrc* pProxy = CUNIT_GetUnit(pPacket->nProxyId, 0);
    if (!(pPlayer && !STATES_CheckState(pPlayer, 186) && !STATES_CheckState(pPlayer, 7)))
        return;
    if (!(pProxy && STATES_CheckState(pProxy, 186)))
        return;
    unsigned char nType = 0;
    if (pPacket->eType >= 0 && pPacket->eType < 3)
        nType = pPacket->eType;
    if (INVENTORY_GetLinkUnitId(sub_0000000140236970(pProxy)) != UNITS_GetUnitId(pProxy))
        return;
    const unsigned int nCount = INVENTORY_GetNumSharedStashProxies(sub_0000000140236970(pPlayer));
    const unsigned char n11 = pPacket->n11;
    const int n13 = pPacket->n13;
    const int nProxyId = UNITS_GetUnitId(pProxy);
    Inventory_1400E4E30* const pInventory = sub_0000000140236970(pPlayer);
    if (!sub_000000014023E650(pInventory, UNITS_GetUnitId(pProxy), n13, n11, 1, nType))
        return;
    if (nCount < (unsigned int)INVENTORY_GetNumSharedStashProxies(sub_0000000140236970(pPlayer)))
    {
        const int nPlayerId = UNITS_GetUnitId(pPlayer);
        INVENTORY_SetLinkUnitId(sub_0000000140236970(pProxy), nPlayerId);
    }
}

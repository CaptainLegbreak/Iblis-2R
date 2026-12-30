#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2InventoryStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x08];
    unsigned char nComponents[16];          // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Table_140761FF0;
struct Record_140214DE0
{
    char unk0x000[0x12E];
    short wType;                            // 0x12E
    char unk0x130[0x1C0 - 0x130];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x220];
    Table_140761FF0* pItemCodes;            // 0x0220
    char unk0x0228[0x15A0 - 0x228];
    Record_140214DE0* pItemsTxt;            // 0x15A0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const int g_000000014163C5C8[1];   // 0x000000014163C5C8
struct Record_1400670E0
{
    char unk0x00[0x84];
    unsigned char nBlockType;               // 0x84
};
struct UnitRecord
{
    char unk0x00[0x45];
    unsigned char nBlockFactor;             // 0x45
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
int MONSTERS_GetComponentCode(D2UnitStrc* pUnit, unsigned int nComponent, unsigned int nType);   // 0x00000001402965B0
int FOG_GetLinkIndexByCode(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the inventory of the unit under the type this function uses
int INVENTORY_GetEquippedShield(D2InventoryStrc* pInventory, D2UnitStrc** ppItem);   // 0x0000000140241450
UnitRecord* sub_000000014006E750(unsigned char nVersion, int nId);   // 0x000000014006E750

__forceinline int UNITS_GetType(const D2UnitStrc* pUnit)
{
    int nType = 6;
    if (pUnit)
        nType = pUnit->dwUnitType;
    return nType;
}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, (nStat << 16) + nLayer, pRecord);
}
__forceinline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit) { return pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr; }
__forceinline signed char MONSTERS_GetComponent(D2UnitStrc* pUnit, unsigned char nComponent)
{
    if (!pUnit || UNITS_GetType(pUnit) != 1)
        return 0;
    if (nComponent >= 16)
        return 0;
    if (!pUnit->pMonsterData)
        return 0;
    return pUnit->pMonsterData->nComponents[nComponent];
}
__forceinline Record_140214DE0* DATATBLS_GetItemRecordFromCode(unsigned char nVersion, unsigned int dwCode)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    const int nIndex = FOG_GetLinkIndexByCode(pDataTables->pItemCodes, dwCode);
    if (nIndex < 0)
        return nullptr;
    return &pDataTables->pItemsTxt[nIndex];
}
__forceinline int MONSTERS_GetCode(D2UnitStrc* pUnit, int nComponent) { return MONSTERS_GetComponentCode(pUnit, nComponent, MONSTERS_GetComponent(pUnit, nComponent)); }
__forceinline bool MONSTERS_HasShield(D2UnitStrc* pUnit)
{
    const unsigned char nType = MONSTERS_GetComponent(pUnit, 7);
    const int nCode = MONSTERS_GetComponentCode(pUnit, 7, nType);
    if (!nCode)
        return false;
    for (unsigned int i = 0; i < 1; ++i)
        if (nCode == g_000000014163C5C8[i])
            return false;
    Record_140214DE0* pRecord = DATATBLS_GetItemRecordFromCode(pUnit->nItemsTxtVersion, nCode);
    return pRecord && pRecord->wType == 2;
}

// The chance to block of a player with a shield or a monster, 75 at most; bToBlock takes in dexterity and level.
// 0x000000014023B4A0
int UNITS_GetBlockRate(D2UnitStrc* pUnit, int bToBlock)
{
    int nBlock = 0;
    switch (pUnit ? pUnit->dwUnitType : 6)
    {
    case 0:
        if (INVENTORY_GetEquippedShield(sub_0000000140236970(pUnit), nullptr))
        {
            nBlock = STATLIST_UnitGetStatValue(pUnit, 20, 0);
            nBlock += sub_000000014006E750(pUnit->nItemsTxtVersion, pUnit->dwClassId)->nBlockFactor;
            if (bToBlock)
            {
                const int nDexterity = STATLIST_UnitGetStatValue(pUnit, 2, 0);
                int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
                nLevel = nLevel > 1 ? nLevel : 1;
                nBlock = nBlock * (nDexterity - 15) / (2 * nLevel);
            }
        }
        break;
    case 1:
        if (Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nItemsTxtVersion, pUnit->dwClassId))
        {
            const unsigned char nType = pRecord->nBlockType;
            if (nType == 1 || nType == 0 && MONSTERS_HasShield(pUnit))
                nBlock = STATLIST_UnitGetStatValue(pUnit, 20, 0);
        }
        break;
    }
    return nBlock < 75 ? nBlock : 75;
}

#include "D2Assert.h"

struct D2ItemsTxt
{
    char unk0x000[0xC8];
    int nWeaponClass;                       // 0x0C8
};
struct D2AnimDataRecordStrc
{
    char szName[8];                         // 0x00
    int dwFrames;                          // 0x08
    int dwAnimSpeed;                        // 0x0C
    unsigned char aFlags[144];              // 0x10
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x88 - 0x08];
    StatList* stats;                        // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x14D8];
    int* pAnimDefaults;                     // 0x14D8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int ITEMSIsA(D2UnitStrc* hItem, int nArg2);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void* sub_0000000140236970(D2UnitStrc* pUnitArg);   // 0x0000000140236970
int D2Common_10884_COMPOSIT_unk(D2UnitStrc* pUnit, int nClassId, int nMode, int nUnitType, void* pInventory, char* szName, unsigned long long nSize, int* pWeaponClass, int bArg9, int nArg10, unsigned char nVersion);   // 0x000000014028E6A0
// iblis: differs the same object, seen through the types this unit names
D2AnimDataRecordStrc* sub_00000001402A4E40(unsigned char nVersion, char* szName);   // 0x00000001402A4E40
// iblis: differs the same object, seen through the types this unit names
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x000000014020E7C0
StatRecord* STATLIST_FindStat(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int STATLIST_GetTotalStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nItemsTxtVersion; }
__forceinline int UNITS_GetClassId(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwClassId : -1; }
__forceinline int ITEMS_GetWeaponClass(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        D2ItemsTxt* pRecord = DATATBLS_GetItemsTxtRecord(pItem->nItemsTxtVersion, pItem->dwClassId);
        if (pRecord)
            return pRecord->nWeaponClass;
    }
    return 0;
}
__forceinline int STATLIST_GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = STATLIST_FindStat(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return STATLIST_GetTotalStat(pStatList, (nStat << 16) + nLayer, pRecord);
}
__forceinline bool ANIMDATA_Get(unsigned char nVersion, char* szName, int* pLength, int* pSpeed)
{
    D2AnimDataRecordStrc* pRecord = sub_00000001402A4E40(nVersion, szName);
    if (pRecord)
    {
        *pLength = pRecord->dwFrames;
        *pSpeed = pRecord->dwAnimSpeed;
        return true;
    }
    DATATBLS_GetDataTables(nVersion);
    return false;
}

struct WeaponCode_14022F0B0 { int nCode; };

// How many frames an attack with a weapon takes a unit, after the weapon's own speed and its attack rate; 45 without an animation.
// 0x000000014022F0B0
int sub_000000014022F0B0(D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    D2_ASSERT(pItem && pItem->dwUnitType == 4);
    D2_ASSERT(ITEMSIsA(pItem, 45));
    D2_ASSERT(pUnit);
    int nLength = 0;
    int nSpeed = 0;
    // non-original: goes through a one-member struct (a four-letter code), for the register it is held in.
    WeaponCode_14022F0B0 tCode;
    tCode.nCode = ITEMS_GetWeaponClass(pItem);
    int nWeaponClass = tCode.nCode;
    char szName[8];
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    D2Common_10884_COMPOSIT_unk(pUnit, pUnit->dwClassId, 7, pUnit->dwUnitType, sub_0000000140236970(pUnit), szName, sizeof(szName), &nWeaponClass, 0, 0, nVersion);
    if (!ANIMDATA_Get(pItem->nItemsTxtVersion, szName, &nLength, &nSpeed))
        return 45;
    D2_ASSERT(nLength);
    int nPercent = 100;
    nPercent += STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 93, 0);
    nPercent += STATLIST_GetStat(pItem, 68, 0);
    nSpeed = nPercent * nSpeed / 100;
    return (nLength << 8) / nSpeed;
}

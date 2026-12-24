#include "D2Assert.h"
#include <stdint.h>

struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[0x1B5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2ItemDataStrc
{
    char aPad00[0x54];
    unsigned char nBodyLoc;                 // 0x54
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    char aPad008[0x04];
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char aPad018[0x28];
    void* pAnimSeq;                         // 0x040
    char aPad048[0x10];
    int n58;                                // 0x058
    char aPad05C[0xCC];
    unsigned int secondaryFlags;            // 0x128
    char aPad12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_140214DE0
{
    char aPad00[0x80];
    unsigned int nValueA;                   // 0x80
    char aPad84[0xC];
    unsigned int n90;                       // 0x90
    char aPad94[0x90];
    unsigned char nBodyLoc;                 // 0x124
    char aPad125[0x9B];
};
struct Inventory
{
    int signature;                          // 0x00
};
struct Grid
{
    char aPad00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
struct Info;
struct GridInfo;
struct Table_140761FF0;
struct D2DataTablesStrc
{
    char aPad0000[0x220];
    Table_140761FF0* pItemCodes;            // 0x0220
    char aPad0260[0x1378];
    Record_140214DE0* pItems;               // 0x15A0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    char aPad08[8];
};
struct Unit2D69D0;
struct ComponentCode
{
    unsigned int dwCode;                    // 0x00
    int n04;                                // 0x04
};
extern GridInfo g_GridInfo;   // 0x00000001418A6950
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern ComponentCode g_0000000141DEBFF0[];   // 0x0000000141DEBFF0

void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110
D2UnitStrc* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
D2UnitStrc* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nComponent);   // 0x000000014023FD90
void INVENTORY_InitializeComponentArray(unsigned char nVersion);   // 0x0000000140241D80
void D2COMMON_11013_ConvertMode(Unit2D69D0*, int*, int*, int*);   // 0x000000014024CFD0
int sub_000000014028EE00(Unit*, unsigned int, unsigned int, int, void*, int*, unsigned char);   // 0x000000014028EE00
// iblis: differs this caller uses the weapon class code it returns in eax
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

__forceinline unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pItem) { return sub_000000014022D2B0(pItem->nVersion, pItem->dwClassId); }
__forceinline unsigned char ITEMS_GetComponent(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_140214DE0* const pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->nBodyLoc;
}
__forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

// The body-location item that supplies a graphics component: INVENTORY_GetCompositItem (0x14023FD90), inlined for one hand.
__forceinline D2UnitStrc* INVENTORY_GetCompositItemInline(Inventory* pInventory, unsigned char nComponent)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;

    D2UnitStrc* pWeapon = sub_000000014023FBB0(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pGrid->slots[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pWeapon)
                        return pItem;
                }
                else if (nComponent == 5 && pItem == pWeapon)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                    return pItem;
            }
        }
    }
    return nullptr;
}
__forceinline int INVENTORY_FindComponentArrayIndex(unsigned int dwCode, unsigned int dwAltCode, unsigned char nVersion)
{
    INVENTORY_InitializeComponentArray(nVersion);
    for (unsigned int i = 1; i < 255; ++i)
    {
        if (g_0000000141DEBFF0[i].dwCode == dwAltCode || g_0000000141DEBFF0[i].dwCode == dwCode)
            return i;
    }
    return 0;
}

__forceinline int COMPOSIT_GetWeaponClassId(D2UnitStrc* pUnit, Inventory* pInventory, int* pWeaponClassId)
{
    unsigned int nUnitType = pUnit->dwUnitType;
    unsigned int nClassId = pUnit->dwClassId;
    int& nMode = *pWeaponClassId;
    if (nUnitType <= 1 && pUnit->pAnimSeq)
        nMode = pUnit->n58;
    else
        nMode = pUnit->mode;
    if (pUnit->secondaryFlags & 8)
        D2COMMON_11013_ConvertMode(reinterpret_cast<Unit2D69D0*>(pUnit), reinterpret_cast<int*>(&nUnitType), reinterpret_cast<int*>(&nClassId), &nMode);
    return sub_000000014028EE00(reinterpret_cast<Unit*>(pUnit), nUnitType, nClassId, nMode, pInventory, pWeaponClassId, pUnit->nVersion);
}

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline Record_140214DE0* DATATBLS_GetItemRecordFromItemCode(uint8_t nVersion, unsigned int nItemCode)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    const int nItemId = sub_0000000140761FF0(pDataTables->pItemCodes, nItemCode);
    if (nItemId < 0)
        return nullptr;
    return &pDataTables->pItems[nItemId];
}

// Gives the other hand of a character who holds a crossbow or a bow its component: the weapon's own, or the light one.
// 0x00000001402420F0
void sub_00000001402420F0(D2UnitStrc* pUnit, unsigned char* pComponents, unsigned char* pColors, D2UnitStrc* pItem)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pItem);
    const unsigned char nBodyLoc = ITEMS_GetBodyLocation(pItem);
    if (nBodyLoc != 4 && nBodyLoc != 5)
        return;

    Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit*>(pUnit)));
    int nMode;
    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, &nMode);
    const unsigned char nComponent = ITEMS_GetComponent(pItem);
    if (nWeaponClass == ' wbx')
    {
        if (nComponent == 5 || nComponent == 6)
        {
            D2UnitStrc* pWeapon = INVENTORY_GetCompositItemInline(pInventory, 5);
            if (pWeapon)
            {
                Record_140214DE0* pRecord = sub_0000000140214DE0(pUnit->nVersion, pWeapon->dwClassId);
                D2_ASSERT(pRecord);
                const unsigned int dwCode = pRecord->nValueA;
                const unsigned int dwAltCode = pRecord->n90;
                const int nCode = INVENTORY_FindComponentArrayIndex(dwCode, dwAltCode, pUnit->nVersion);
                if (nCode <= 0)
                {
                    pComponents[6] = 0xFF;
                    pColors[6] = 0xFF;
                }
                else
                {
                    pComponents[6] = (unsigned char)nCode;
                }
            }
        }
    }
    else if (nWeaponClass == ' wob')
    {
        if (nComponent == 6)
        {
            Record_140214DE0* pRecord = DATATBLS_GetItemRecordFromItemCode(pUnit->nVersion, ' til');
            if (pRecord)
            {
                const unsigned int dwCode = pRecord->nValueA;
                const unsigned int dwAltCode = pRecord->n90;
                const int nCode = INVENTORY_FindComponentArrayIndex(dwCode, dwAltCode, pUnit->nVersion);
                if (!nCode)
                {
                    pComponents[5] = 0xFF;
                    pColors[5] = 0xFF;
                }
                else
                {
                    pComponents[5] = (unsigned char)nCode;
                }
            }
        }
    }
}

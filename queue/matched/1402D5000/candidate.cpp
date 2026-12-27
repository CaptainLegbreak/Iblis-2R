// iblis: std:c++17
#include "D2Assert.h"
#include <string.h>

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x88 - 0x04];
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
struct D2GameStrc;
struct D2InventoryStrc;

struct Entry_1402D7610
{
    int nValue;                             // 0x00
    unsigned char nFlag;                    // 0x04

    Entry_1402D7610();   // 0x00000001402D9190
};
struct Vitals_1402D1C20
{
    int aValues[10];                        // 0x00
};
struct Grid_1402D5270
{
    int aValues[6];                         // 0x00
};
struct UnitAndGame
{
    D2UnitStrc* const* pUnit;               // 0x00
    D2GameStrc* const* pGame;               // 0x08
};

void sub_00000001402D1C20(D2UnitStrc* pUnit, Vitals_1402D1C20* pOut);   // 0x00000001402D1C20
void sub_00000001402D5270(const UnitAndGame* pArgs, Grid_1402D5270* pOut);   // 0x00000001402D5270
void sub_00000001402D5460(const UnitAndGame* pArgs, Grid_1402D5270* pOut);   // 0x00000001402D5460
void sub_00000001402D55B0(const UnitAndGame* pArgs, Grid_1402D5270* pOut);   // 0x00000001402D55B0
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* p);   // 0x000000014023FBB0
// iblis: differs the same objects under the type names this unit uses
void sub_00000001402D7610(D2UnitStrc* pUnit, unsigned short* pIds, unsigned long long* pIdCount,
                          Entry_1402D7610* pEntries, unsigned long long* pEntryCount);   // 0x00000001402D7610

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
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

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return (pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31))) != 0;
    return 0;
}

struct Storage;
bool sub_00000001402D7880(Storage* pThis, int nObjectId, unsigned int nDistance);   // 0x00000001402D7880

// An inventory laid out on its own: which cells are taken, what lies where, and the item sets it holds.
struct Storage
{
    D2UnitStrc* pUnit;                      // 0x0000
    D2InventoryStrc* pInventory;            // 0x0008
    D2GameStrc* pGame;                      // 0x0010
    D2UnitStrc* pLeftHandWeapon;            // 0x0018
    bool bNearBank;                         // 0x0020
    struct VitalsOf : Vitals_1402D1C20
    {
        VitalsOf(D2UnitStrc* pUnit) { sub_00000001402D1C20(pUnit, this); }
    } tVitals;                              // 0x0024
    struct Grid4 : Grid_1402D5270
    {
        Grid4(const UnitAndGame& tArgs) { sub_00000001402D5270(&tArgs, this); }
    } tGridSize4;                           // 0x004C
    struct Grid0 : Grid_1402D5270
    {
        Grid0(const UnitAndGame& tArgs) { sub_00000001402D5460(&tArgs, this); }
    } tGridSize0;                           // 0x0064
    struct Grid3 : Grid_1402D5270
    {
        Grid3(const UnitAndGame& tArgs) { sub_00000001402D55B0(&tArgs, this); }
    } tGridSize3;                           // 0x007C
    unsigned char aCells0[16][16];          // 0x0094
    unsigned char aCells4[16][16];          // 0x0194
    unsigned char aCells3[16][16];          // 0x0294
    D2UnitStrc* aItems4[16][16];            // 0x0398
    D2UnitStrc* aItems0[16][16];            // 0x0B98
    D2UnitStrc* aItems3[16][16];            // 0x1398
    D2UnitStrc* aBodyLocs[10];              // 0x1B98
    D2UnitStrc* aBelt[16];                  // 0x1BE8
    D2UnitStrc* aSwapBodyLocs[2];           // 0x1C68
    D2UnitStrc* pCursor;                    // 0x1C78
    unsigned short nBoxes;                  // 0x1C80
    Entry_1402D7610 aOwnerEntries[0xD0];    // 0x1C84
    Entry_1402D7610 aEntries[0x31D];        // 0x2304
    unsigned long long nOwnerEntries;       // 0x3BF0
    unsigned long long nEntries;            // 0x3BF8
    unsigned short aIds[0x31D];             // 0x3C00
    unsigned short aOwnerIds[0x31D];        // 0x423A
    unsigned long long nOwnerIds;           // 0x4878
    unsigned long long nIds;                // 0x4880

    Storage(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, D2GameStrc* pGame, D2UnitStrc** ppItems, unsigned long long nItems);
};

// 0x00000001402D5000
Storage::Storage(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, D2GameStrc* pGame, D2UnitStrc** ppItems, unsigned long long nItems)
    : pUnit(pUnit)
    , pInventory(pInventory)
    , pGame(pGame)
    , pLeftHandWeapon(INVENTORY_GetLeftHandWeapon(pInventory))
    , bNearBank(sub_00000001402D7880(this, 0x10B, 0x32))
    , tVitals(pUnit)
    , tGridSize4(UnitAndGame{&pUnit, &pGame})
    , tGridSize0(UnitAndGame{&pUnit, &pGame})
    , tGridSize3(UnitAndGame{&pUnit, &pGame})
    , aCells0{}
    , aCells4{}
    , aCells3{}
    , aItems4{}
    , aItems0{}
    , aItems3{}
    , aBodyLocs{}
    , aBelt{}
    , aSwapBodyLocs{}
    , pCursor(nullptr)
    , nBoxes(0)
    , nOwnerEntries(0)
    , nEntries(0)
    , nOwnerIds(0)
    , nIds(0)
{
    if (UNITS_GetUnitType(pUnit) == 1 || STATES_CheckState(pUnit, 7))
        return;
    for (D2UnitStrc** ppItem = ppItems; ppItem != ppItems + nItems; ++ppItem)
        sub_00000001402D7610(*ppItem, aOwnerIds, &nOwnerIds, aOwnerEntries, &nOwnerEntries);
}

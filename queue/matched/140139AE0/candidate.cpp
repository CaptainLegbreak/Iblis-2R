#include "D2Assert.h"

struct Unit
{
    int type;                               // 0x00
    unsigned classId;                       // 0x04
    char pad08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};
struct Inventory
{
    unsigned int signature;
};
struct Grid
{
    unsigned char reserved[24];
    Unit** slots;
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo; // 0x00000001418A6950
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info); // 0x000000014023E110
void* GetPlayerData(Unit*); // 0x0000000140236970
int sub_0000000140227820(Unit*); // 0x0000000140227820

struct Record_140214DE0
{
    char pad00[0x140];
    unsigned char nBelt;                    // 0x140
};
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned); // 0x0000000140214DE0

struct Belt_140139AE0
{
    char pad00[4];
    unsigned char nBoxes;                   // 0x04
    char pad05[0x11B];
};
struct Tables
{
    char pad[0x1558];
    Belt_140139AE0* belts;                  // 0x1578
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0

inline Unit* GetBeltItem_140139AE0(Unit* pPlayer)
{
    Inventory* inventory = static_cast<Inventory*>(GetPlayerData(pPlayer));
    if (!inventory)
        return nullptr;
    if (inventory->signature != 0x01020304)
        return nullptr;
    Grid* grid = INVENTORY_GetGrid(inventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!grid)
        return nullptr;
    return grid->slots[8];
}

// The number of belt boxes the player has: the equipped belt's, or the default belt's (row 2) without one.
// 0x0000000140139AE0
int sub_0000000140139AE0(Unit* pPlayer)
{
    int nBoxes = 0;
    if (pPlayer)
    {
        Unit* pBelt = GetBeltItem_140139AE0(pPlayer);
        unsigned char nVersion = pPlayer->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        D2DataTablesSlotStrc* pSlot = &g_aDataTables[nVersion];
        nBoxes = pSlot->pDataTables->belts[2].nBoxes;
        if (pBelt && sub_0000000140227820(pBelt) == 19)
        {
            D2_ASSERT(pBelt->type == 4);
            Record_140214DE0* pRecord = sub_0000000140214DE0(pBelt->tableIndex, pBelt->classId);
            D2_ASSERT(pRecord);
            if (pRecord->nBelt < 7)
                nBoxes = g_aDataTables[nVersion].pDataTables->belts[pRecord->nBelt].nBoxes;
        }
    }
    return nBoxes;
}

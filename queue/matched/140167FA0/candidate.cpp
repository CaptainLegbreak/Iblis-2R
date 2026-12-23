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
extern GridInfo g_GridInfo; // 0x0000000141995918
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info); // 0x0000000140285100
void* GetPlayerData(Unit*); // 0x000000014027D6D0
int sub_000000014026E6D0(Unit*); // 0x000000014026E6D0

struct Record_14025BCE0
{
    char pad00[0x140];
    unsigned char nBelt;                    // 0x140
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned); // 0x000000014025BCE0

struct Belt_140167FA0
{
    char pad00[4];
    unsigned char nBoxes;                   // 0x04
    char pad05[0x11B];
};
struct Tables
{
    char pad[0x1578];
    Belt_140167FA0* belts;                  // 0x1578
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40

inline Unit* GetBeltItem_140167FA0(Unit* pPlayer)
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
// 0x0000000140167FA0
int sub_0000000140167FA0(Unit* pPlayer)
{
    int nBoxes = 0;
    if (pPlayer)
    {
        Unit* pBelt = GetBeltItem_140167FA0(pPlayer);
        unsigned char nVersion = pPlayer->tableIndex;
        D2_ASSERT(nVersion >= 1 && nVersion <= 3);
        D2DataTablesSlotStrc* pSlot = &g_aDataTables[nVersion];
        nBoxes = pSlot->pDataTables->belts[2].nBoxes;
        if (pBelt && sub_000000014026E6D0(pBelt) == 19)
        {
            D2_ASSERT(pBelt->type == 4);
            Record_14025BCE0* pRecord = sub_000000014025BCE0(pBelt->tableIndex, pBelt->classId);
            D2_ASSERT(pRecord);
            if (pRecord->nBelt < 7)
                nBoxes = g_aDataTables[nVersion].pDataTables->belts[pRecord->nBelt].nBoxes;
        }
    }
    return nBoxes;
}

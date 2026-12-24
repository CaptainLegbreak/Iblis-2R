// Tells whether an item can go to a place in a player's inventory: the cursor (empty), a belt slot (beltable and
// empty), one of the three grids (fits there; a Horadric Cube never goes into the cube's own grid) or a body
// location (allowed for the class, the owner and the item, and empty).

struct D2UnitStrc;

struct ItemPlace_1402D62F0
{
    int nPlace;                             // 0x00
    int nGrid;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};

struct GridSize_1402D62F0
{
    unsigned char nWidth;
    unsigned char nHeight;
};

struct Inventory_1402D62F0
{
    D2UnitStrc* pOwner;                     // 0x00
    char _unk0x008[0xB0 - 0x08];
    GridSize_1402D62F0 tGridSize4;          // 0xB0
    char _unk0x0B2[0xC8 - 0xB2];
    GridSize_1402D62F0 tGridSize0;          // 0xC8
    char _unk0x0CA[0xE0 - 0xCA];
    GridSize_1402D62F0 tGridSize3;          // 0xE0
    char _unk0x0E2[0xF8 - 0xE2];
    unsigned char aCells0[0x100];           // 0xF8
    unsigned char aCells4[0x100];           // 0x1F8
    unsigned char aCells3[0x100];           // 0x2F8
    char _unk0x3F8[0x1BF0 - 0x3F8];
    D2UnitStrc* aBodyLocs[11];              // 0x1BF0
    D2UnitStrc* aBelt[5];                   // 0x1C48
    D2UnitStrc* aSwapBodyLocs[13];          // 0x1C70
    D2UnitStrc* pCursor;                    // 0x1CD8
};

int sub_00000001402275A0(D2UnitStrc* pUnit);   // 0x00000001402275A0
int sub_0000000140228CE0(D2UnitStrc* pItem);   // 0x0000000140228CE0
// iblis: differs takes the item as D2UnitStrc
bool sub_00000001402D5B00(Inventory_1402D62F0* pInventory, D2UnitStrc* pItem, int nBodyLoc);   // 0x00000001402D5B00
bool sub_00000001402D5C80(Inventory_1402D62F0* pInventory, int nBodyLoc);   // 0x00000001402D5C80
bool sub_00000001402D5F10(Inventory_1402D62F0* pInventory, D2UnitStrc* pItem, ItemPlace_1402D62F0* pPlace);   // 0x00000001402D5F10
bool sub_00000001402D61F0(Inventory_1402D62F0* pInventory, D2UnitStrc* pItem, ItemPlace_1402D62F0* pPlace, GridSize_1402D62F0* pSize, unsigned char* pCells);   // 0x00000001402D61F0
// iblis: differs named struct types for the inventory, the place and the grid size

// 0x00000001402D62F0
bool sub_00000001402D62F0(Inventory_1402D62F0* pInventory, D2UnitStrc* pItem, ItemPlace_1402D62F0* pPlace)
{
    if (pPlace->nPlace == 4)
    {
        return pInventory->pCursor == nullptr;
    }

    if (pPlace->nPlace == 2)
    {
        return sub_0000000140228CE0(pItem) && !pInventory->aBelt[pPlace->nX];
    }

    if (pPlace->nGrid == 0)
    {
        return sub_00000001402D61F0(pInventory, pItem, pPlace, &pInventory->tGridSize0, pInventory->aCells0);
    }

    if (pPlace->nGrid == 3)
    {
        return sub_00000001402275A0(pItem) != 0x20786F62
            && sub_00000001402D61F0(pInventory, pItem, pPlace, &pInventory->tGridSize3, pInventory->aCells3);
    }

    if (pPlace->nGrid == 4)
    {
        return sub_00000001402D61F0(pInventory, pItem, pPlace, &pInventory->tGridSize4, pInventory->aCells4);
    }

    if (pPlace->nBodyLoc < 11)
    {
        return sub_00000001402D5F10(pInventory, pItem, pPlace) && sub_00000001402D5C80(pInventory, pPlace->nBodyLoc)
            && sub_00000001402D5B00(pInventory, pItem, pPlace->nBodyLoc) && !pInventory->aBodyLocs[pPlace->nBodyLoc];
    }

    return sub_00000001402D5F10(pInventory, pItem, pPlace) && sub_00000001402D5C80(pInventory, pPlace->nBodyLoc)
        && sub_00000001402D5B00(pInventory, pItem, pPlace->nBodyLoc) && !pInventory->aSwapBodyLocs[pPlace->nBodyLoc];
}

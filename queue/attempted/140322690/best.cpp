#include "D2Assert.h"

// A lambda over an inventory's storage: takes the item stored at a position out of it. The item must be there,
// belong to this inventory and sit at exactly that position; its mode is set back, it leaves the stash pages'
// lists, and the inventory lets it go.

struct D2GameStrc;
struct D2InventoryStrc;

struct Position
{
    int type;
    int location;
    unsigned short x;
    unsigned short y;
    int mode;
};

struct Storage_140322690
{
    struct D2UnitStrc* pOwner;              // 0x00
    D2InventoryStrc* pInventory;            // 0x08
    D2GameStrc* pGame;                      // 0x10
};

struct D2ItemExtraStrc
{
    D2InventoryStrc* pParentInv;            // 0x00
};

struct D2ItemDataStrc
{
    char _unk0x00[0x54];
    unsigned char nInvPage;                 // 0x54
    unsigned char nBodyLoc;                 // 0x55
    char _unk0x56[0xA0 - 0x56];
    D2ItemExtraStrc tExtra;                 // 0xA0
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x0C - 0x04];
    int dwItemMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x38 - 0x18];
    D2StaticPathStrc* pStaticPath;          // 0x38
};

// Partial storage layout: three16x16 pointer grids followed by mode/equipment lists.
struct Storage {char prefix[0x3f8];void* grid4[16][16];void* grid0[16][16];void* grid3[16][16];void* modes[10];void* equipment[16];void* modesHigh[2];void* special;};
// The verified body of 0x0000000140321250, here with internal linkage so that the compiler knows, as LTCG did, that
// it leaves rdx and r10 alone (see docs/MATCHING_LESSONS.md, 0x14066E050).
namespace storage
{
// 0x0000000140321250
static __declspec(noinline) void** sub_0000000140321250(Storage* self,Position* position) {
 if(position->type==4)return &self->special;
 if(position->type==2)return &self->equipment[position->x];
 if(position->location==0)return &self->grid0[position->x][position->y];
 if(position->location==4)return &self->grid4[position->x][position->y];
 if(position->location==3)return &self->grid3[position->x][position->y];
 if(position->mode<11)return &self->modes[position->mode-1];
 return &self->modesHigh[position->mode-11];
}
}
void sub_0000000140318EA0(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nMode, int nNewMode);   // 0x0000000140318EA0
void sub_0000000140288930(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140288930
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x0000000140284D40
// iblis: differs its own source (submitted 2026-12-23) returns int and takes the item; the older declarations ignore the result

inline D2InventoryStrc* ITEMS_GetParentInventory(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        D2ItemExtraStrc* pExtra = &pItem->pItemData->tExtra;
        if (pExtra)
            return pExtra->pParentInv;
    }
    return nullptr;
}

inline unsigned char ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    unsigned char nBodyLoc = 0xFF;
    if (pItem->pItemData)
        nBodyLoc = pItem->pItemData->nBodyLoc;
    return nBodyLoc;
}

inline unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    unsigned char nPage = 0;
    if (pItem->pItemData)
        nPage = pItem->pItemData->nInvPage;
    return nPage;
}

struct Lambda_140322690
{
    Storage_140322690* pStorage;

    void operator()(const Position* pPosition) const;
};

// 0x0000000140322690
void Lambda_140322690::operator()(const Position* pPosition) const
{
    Storage_140322690* pThisStorage = pStorage;
    D2UnitStrc* pItem = (D2UnitStrc*)*storage::sub_0000000140321250((Storage*)pThisStorage, (Position*)pPosition);
    D2_ASSERT(pItem && pItem->dwUnitType == 4);
    D2_ASSERT(ITEMS_GetParentInventory(pItem) == pThisStorage->pInventory);

    const Position tPosition = { pItem->dwItemMode, ITEMS_GetBodyLocation(pItem), (unsigned short)pItem->pStaticPath->nXPos, (unsigned short)pItem->pStaticPath->nYPos, ITEMS_GetInvPage(pItem) };
    D2_ASSERT(tPosition.type == pPosition->type && tPosition.mode == pPosition->mode && tPosition.location == pPosition->location &&
              tPosition.x == pPosition->x && tPosition.y == pPosition->y);

    sub_0000000140318EA0(pThisStorage->pGame, pItem, pThisStorage->pOwner, 0, 0);
    if (pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->nInvPage == 4 || pItem->pItemData->nInvPage == 5))
    {
        sub_0000000140288930(pStorage->pInventory, pItem);
    }

    D2_ASSERT(pStorage->pInventory && ITEMS_GetParentInventory(pItem) == pStorage->pInventory);
    INVENTORY_RemoveItem(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    D2_ASSERT(!ITEMS_GetParentInventory(pItem));
}

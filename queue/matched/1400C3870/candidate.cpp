#include <string.h>
typedef unsigned char uint8_t;

struct Unit;
struct GridInfo;
struct Grid
{
    uint8_t nWidth;                         // 0x00
    uint8_t nHeight;                        // 0x01
    char aUnk02[0x16];                      // 0x02
    Unit** slots;                           // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct DynamicPath_1400C3870
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
};
struct StaticPath_1400C3870
{
    char aUnk00[0x10];                      // 0x00
    int nX;                                 // 0x10
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    char aUnk0C[0x2C];                      // 0x0C
    DynamicPath_1400C3870* pDynamicPath;    // 0x38, a static path for objects, items and tiles
};
extern GridInfo g_BeltGridInfo;   // 0x0000000141995930
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100

inline int UNITS_GetX(Unit* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_1400C3870*)pUnit->pDynamicPath)->nX;
    }
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->nX : 0;
}
inline Unit* GetBeltItem(Inventory* pInventory, int nSlot)
{
    if (!pInventory || pInventory->signature != 0x01020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 1, (const Info*)&g_BeltGridInfo);
    if (!pGrid)
        return nullptr;
    if (nSlot < 0 || nSlot >= 16)
        return nullptr;
    return pGrid->slots[nSlot];
}

// What moves down in a belt column when one of its items goes: the items, where they are and where they go.
struct BeltShift_1400C3870
{
    int aIds[3];                            // 0x00
    int aFrom[3];                           // 0x0C
    int aTo[3];                             // 0x18
    unsigned int nSlot;                     // 0x24
    int nItem;                              // 0x28

    BeltShift_1400C3870(Inventory* pInventory, Unit* pItem);
};

// 0x00000001400C3870
BeltShift_1400C3870::BeltShift_1400C3870(Inventory* pInventory, Unit* pItem) : nSlot(UNITS_GetX(pItem)), nItem(pItem->id)
{
    memset(aIds, -1, sizeof(aIds));
    for (int i = 0; i < 3; ++i)
        aFrom[i] = 0;
    int* pTo = aTo;
    pTo[0] = 0;
    pTo[1] = 0;
    pTo[2] = 0;
    unsigned long long nFirst = nSlot & 3;
    while (nFirst < nSlot && GetBeltItem(pInventory, (int)nFirst))
        nFirst += 4;
    unsigned long long nCount = 0;
    for (unsigned long long n = nFirst; n < 16; n += 4)
    {
        if (n == nSlot)
            continue;
        if (Unit* pMoved = GetBeltItem(pInventory, (int)n))
        {
            aIds[nCount] = pMoved->id;
            aFrom[nCount] = (uint8_t)n;
            aTo[nCount] = (uint8_t)(nFirst + nCount * 4);
            ++nCount;
        }
    }
}

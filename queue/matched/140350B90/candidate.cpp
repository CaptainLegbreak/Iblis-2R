#include <algorithm>
struct Unit_140236970;
struct Info;
struct Inventory { unsigned signature; };
struct Grid { char pad00[0x18]; void** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x00000001418A6950
struct Stats { char pad[0x1c]; int flags; };
struct Unit { char pad[0x88]; Stats* stats; };
struct Entry { unsigned short nLayer; unsigned short nStat; int nValue; };

void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* inventory, unsigned long long index, const Info* info);   // 0x000000014023E110
int sub_000000014020FC60(Stats*, int, Entry*, int); // 0x000000014020FC60
int IsA(void*, int);   // 0x000000014022CD00

// The equipped items in the two hand slots, or null.
inline void* GetLeftHandItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[4];
    }
    return nullptr;
}

inline void* GetRightHandItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[5];
    }
    return nullptr;
}

// The value of stat 0x15C for the unit: a layer-0 entry sets it, and an entry whose layer is an item type held in
// either hand raises it to that entry's value.
// 0x0000000140350B90
int sub_0000000140350B90(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    int nResult = 0;
    void* pRight = nullptr;
    void* pLeft = nullptr;
    Inventory* pInventory = (Inventory*)sub_0000000140236970((Unit_140236970*)pUnit);
    if (pInventory)
    {
        pLeft = GetLeftHandItem(pInventory);
        pRight = GetRightHandItem(pInventory);
    }
    Entry aEntries[32];
    int nCount;
    Stats* pStats = pUnit->stats;
    if (!pStats)
        nCount = 0;
    else if (pStats->flags >= 0)
        nCount = 0;
    else
        nCount = sub_000000014020FC60(pStats, 0x15C, aEntries, 32);
    long long n = nCount;
    if (n > 0)
    {
    long long i = 0;
    do
    {
        int nLayer = aEntries[i].nLayer;
        int nValue = aEntries[i].nValue;
        if (!nLayer)
            nResult = nValue;
        else if (pRight && IsA(pRight, nLayer))
            nResult = nValue <= nResult ? nResult : nValue;
        else if (pLeft && IsA(pLeft, nLayer))
        {
            if (nValue > nResult)
                nResult = nValue;
        }
        ++i;
    } while (i < n);
    }
    return nResult;
}

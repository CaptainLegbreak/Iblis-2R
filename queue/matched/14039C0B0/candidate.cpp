#include <algorithm>
struct Unit_14027D6D0;
struct Info;
struct Inventory { unsigned signature; };
struct Grid { char pad00[0x18]; void** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Stats { char pad[0x1c]; int flags; };
struct Unit { char pad[0x88]; Stats* stats; };
struct Entry { unsigned short nLayer; unsigned short nStat; int nValue; };

void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Grid* sub_0000000140285100(Inventory* inventory, unsigned long long index, const Info* info);   // 0x0000000140285100
int sub_0000000140256420(Stats*, int, Entry*, int); // 0x0000000140256420
int IsA(void*, int);   // 0x0000000140273980

// The equipped items in the two hand slots, or null.
inline void* GetLeftHandItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = sub_0000000140285100(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[4];
    }
    return nullptr;
}

inline void* GetRightHandItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
    {
        Grid* pGrid = sub_0000000140285100(pInventory, 0, (const Info*)&g_GridInfo);
        if (pGrid)
            return pGrid->slots[5];
    }
    return nullptr;
}

// The value of stat 0x15C for the unit: a layer-0 entry sets it, and an entry whose layer is an item type held in
// either hand raises it to that entry's value.
// 0x000000014039C0B0
int sub_000000014039C0B0(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    int nResult = 0;
    void* pRight = nullptr;
    void* pLeft = nullptr;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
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
        nCount = sub_0000000140256420(pStats, 0x15C, aEntries, 32);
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

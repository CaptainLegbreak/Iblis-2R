#include "D2Assert.h"
struct Stat {int packed,value;};
struct StatsArray {Stat* data;unsigned long long count;};
struct StatList {char pad00[0x1c];int flags;char pad20[0x10];StatsArray base;char pad40[0x68];StatsArray full;};
inline int FindFirst(StatsArray* array,const int& packed){auto first=array->data;auto last=first+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->packed<packed)first=middle+1;else last=middle;}if(first==array->data+array->count)return -1;return int(first-array->data);}
// STATLIST_CopyStatsOfId, Codex00626110.
// 0x000000014020FC60
static __declspec(noinline) int sub_000000014020FC60(StatList* list,int stat,Stat* buffer,int max){if(!list)return 0;auto array=list->flags<0?&list->full:&list->base;int index=FindFirst(array,stat<<16);if(index<0)return 0;int copied=0;auto p=&array->data[index];while((unsigned long long)index<array->count){int packed=p->packed;if(((packed>>16)&0xffff)!=stat)return copied;if(copied>=max)return copied;buffer->packed=packed;buffer->value=p->value;++copied;++index;++p;++buffer;}return copied;}

struct Stats
{
    char pad00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitStrc
{
    char pad00[0x88];
    Stats* pStats;                          // 0x88
};
struct Entry
{
    unsigned short nParam;                  // 0x00
    unsigned short nStat;                   // 0x02
    int nValue;                             // 0x04
};
struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Grid
{
    char pad00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110
int sub_000000014023D330(D2UnitStrc* pUnit);   // 0x000000014023D330
bool sub_0000000140239C30(D2UnitStrc* pUnit);   // 0x0000000140239C30
bool sub_000000014023B140(void* pArg1, unsigned char nArg2, void* pArg3, void* pArg4, unsigned short nArg5, int nArg6);   // 0x000000014023B140

static __forceinline bool INVENTORY_Valid(Inventory* p) { return p && p->signature == 0x1020304; }
static __forceinline Inventory* INVENTORY_Get(Inventory* p) { return p && p->signature == 0x1020304 ? p : nullptr; }
// The item worn at a place of the body.
static __forceinline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    pInventory = INVENTORY_Get(pInventory); if (!pInventory) return nullptr;
    Grid* const pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}
static __forceinline void GetHands(Inventory* p, D2UnitStrc*& a, D2UnitStrc*& b) { a = INVENTORY_GetItemFromBodyLoc(p, 5); b = INVENTORY_GetItemFromBodyLoc(p, 4); }
struct Hands { D2UnitStrc* pRight; D2UnitStrc* pLeft; Hands(Inventory* p) { pLeft = INVENTORY_GetItemFromBodyLoc(p, 5); pRight = INVENTORY_GetItemFromBodyLoc(p, 4); } };
// Copies the unit's entries of one stat.
static __forceinline int STATLIST_CopyStats(D2UnitStrc* pUnit, int nStat, Entry* pBuffer, int nMax)
{
    D2_ASSERT(pUnit);
    Stats* const pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    if (pStats->nFlags >= 0)
        return 0;
    return sub_000000014020FC60((StatList*)pStats, nStat, (Stat*)pBuffer, nMax);
}

static __forceinline bool Fits(D2UnitStrc* pUnit, bool bTwo, D2UnitStrc* pLeft, D2UnitStrc* pRight, const Entry& e) { return sub_000000014023B140(pUnit, bTwo, pLeft, pRight, e.nParam >> 14, e.nParam & 0x3FFF); }
// The sum of a stat over the kinds of weapon that the unit holds now.
// 0x000000014023B310
int sub_000000014023B310(D2UnitStrc* pUnit, int nStat)
{
    
    const int nStatId = nStat;
    Inventory* const pInventory = sub_0000000140236970(pUnit);
    
    D2UnitStrc* pLeft; D2UnitStrc* pRight; GetHands(pInventory, pRight, pLeft);
    const bool bTwoWeapons = sub_000000014023D330(pUnit) && sub_0000000140239C30(pUnit);
    Entry aEntries[32];
    const int nEntries = STATLIST_CopyStats(pUnit, nStat, aEntries, 32);
    int nTotal = 0;
    for (int i = 0; i < nEntries; ++i)
    {
        const unsigned short nParam = aEntries[i].nParam;
        if (sub_000000014023B140(pUnit, bTwoWeapons, pLeft, pRight, nParam >> 14, nParam & 0x3FFF))
            nTotal += aEntries[i].nValue;
    }
    return nTotal;
}

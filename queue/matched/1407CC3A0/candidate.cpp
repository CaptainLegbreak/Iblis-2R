#include <iterator>

struct Item_00000001407CBDC0
{
    char pad00[0x40];
    unsigned short nFlags;                      // 0x40
};

// One 0x80-byte slot of the handle table.
struct Items_00000001407CBDC0
{
    Item_00000001407CBDC0** ppData;             // 0x00
    unsigned long long nCount;                  // 0x08

    __forceinline Item_00000001407CBDC0** begin() const { return ppData; }
    __forceinline Item_00000001407CBDC0** end() const { return ppData + nCount; }
};

struct Slot_00000001407CBDC0
{
    char pad00[0x50];
    Items_00000001407CBDC0 tItems;              // 0x50
    char pad60[0x20];
};

// The handle table: pages of slot indices and the slot array.
struct Table_00000001407CBDC0
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Slot_00000001407CBDC0* pSlots;              // 0x38
};

struct Filter_00000001407CBDC0
{
    Table_00000001407CBDC0* pTable;             // 0x00
    unsigned short nMask;                       // 0x08
};

// 0x00000001407CBDC0
static __declspec(noinline) bool sub_00000001407CBDC0(Filter_00000001407CBDC0* pThis, unsigned int nHandle, unsigned int nOther)
{
    Table_00000001407CBDC0* pTable = pThis->pTable;
    const Slot_00000001407CBDC0* pOther = &pTable->pSlots[pTable->ppPages[(nOther >> 8) & 0xFFF][nOther & 0xFF]];
    unsigned short nOtherFlags = 0;
    unsigned short nFlags = nOtherFlags;
    const Slot_00000001407CBDC0* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    for (Item_00000001407CBDC0* pItem : pSlot->tItems)
        nFlags |= pItem->nFlags;
    if (!(nFlags & pThis->nMask))
        return false;
    for (Item_00000001407CBDC0* pItem : pOther->tItems)
        nOtherFlags |= pItem->nFlags;
    if (nOtherFlags & pThis->nMask)
        return false;
    return true;
}

// The entities of a registry, handled from the last to the first.
using ReverseIt_1407CC820 = std::reverse_iterator<unsigned int*>;
struct Less_1407CC3A0 : Filter_00000001407CBDC0
{
    bool operator()(const unsigned int& a, const unsigned int& b) { return sub_00000001407CBDC0(this, a, b); }
};

// The middle one of three.
template<class It, class Pred> inline It Median(It a, It b, It c, Pred tPred)
{
    if (tPred(*a, *b))
    {
        if (tPred(*b, *c))
            return b;
        if (tPred(*a, *c))
            return c;
        return a;
    }
    if (tPred(*a, *c))
        return a;
    if (tPred(*b, *c))
        return c;
    return b;
}

// Picks the value to part a range at: the middle of the middles of three groups of three.
// 0x00000001407CC3A0
ReverseIt_1407CC820 sub_00000001407CC3A0(ReverseIt_1407CC820 tFirst, ReverseIt_1407CC820 tLast, Less_1407CC3A0 tPred)
{
    const ReverseIt_1407CC820 tMid = tFirst + (tLast - tFirst) / 2;
    --tLast;
    const long long nStep = (tLast - tFirst + 1) / 8;
    const ReverseIt_1407CC820 a = Median(tFirst, tFirst + nStep, tFirst + 2 * nStep, tPred);
    const ReverseIt_1407CC820 b = Median(tMid - nStep, tMid, tMid + nStep, tPred);
    const ReverseIt_1407CC820 c = Median(tLast - 2 * nStep, tLast - nStep, tLast, tPred);
    return Median(a, b, c, tPred);
}

#include "D2Assert.h"
// Property function: packs the property's layer (0-3) and its min/max (each biased by 256 into 10 bits) into one
// value and sets it as the stat on the item's stat list.
struct StatList;
struct Unit;
StatList* sub_00000001402CD720(Unit *, Unit *, int, int);   // 0x00000001402CD720
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short); // 0x0000000140254220

struct Property_1402CF100
{
    int n00;                                // 0x00
    unsigned int nLayer;                    // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

// 0x00000001402CF100
long long sub_00000001402CF100(unsigned char nVersion, long long nArg2, void* pUnit, void* pItem, Property_1402CF100* pProperty,
    long long nStat, int nSet, int nState, int nFlags)
{
    int nMin = pProperty->nMin;
    int nMax = pProperty->nMax;
    D2_ASSERT(nMin <= nMax);
    unsigned int nLow = nMin + 0x100;
    unsigned int nLayer = pProperty->nLayer;
    unsigned int nHigh = nMax + 0x100;
    StatList* pList = sub_00000001402CD720((Unit*)pUnit, (Unit*)pItem, nState, nFlags);
    D2_ASSERT(pList);
    D2_ASSERT(nLayer <= 3);
    D2_ASSERT(nLow <= 0x3FF);
    D2_ASSERT(nHigh <= 0x3FF);
    STATLIST_SetStatValue(nVersion, pList, (int)nStat, nLayer + 4 * (((nMax + 0x100) << 10) + nLow), 0);
    return 1;
}

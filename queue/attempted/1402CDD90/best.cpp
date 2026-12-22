// iblis: std:c++17
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400F94C0;
struct StatList;
struct StatRecord;
struct Unit;
void sub_00000001402CD800(unsigned char, Unit*, int);   // 0x00000001402CD800
void sub_0000000140256800(int nType, unsigned int* pValue);   // 0x0000000140256800
StatList* sub_00000001402CD720(Unit* owner, Unit* fallback, int state, int flags);   // 0x00000001402CD720
Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList *, int, StatRecord *);   // 0x0000000140250EA0
void sub_0000000140254130(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x0000000140254130

struct Property_1402CDD90
{
    int nProperty;                          // 0x00
    unsigned int nValue;                    // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

// Applies a property's fixed value to a stat (layer 0) on the item's stat list. For the three item damage and
// armour percent stats (0x10 to 0x12), or for property type 1, the item is prepared first (0x1402CD800). With
// bUseBase set, the stat's current base value is taken off instead of the property's value being added.
// 0x00000001402CDD90
int sub_00000001402CDD90(uint8_t nVersion, int nType, Unit* pUnit, Unit* pItem, const Property_1402CDD90* pProperty, int nStat, int bUseBase, int nState, int nFlags)
{
    D2_ASSERT(pProperty);
    unsigned int nValue = pProperty->nValue;
    if (!nValue)
        return 0;
    if (nStat == 0x10 || nStat == 0x11 || nStat == 0x12 || nType == 1)
        sub_00000001402CD800(nVersion, pItem, nStat);
    sub_0000000140256800(nStat, &nValue);
    StatList* pStatList = sub_00000001402CD720(pUnit, pItem, nState, nFlags);
    D2_ASSERT(pStatList);
    int nApplied;
    if (bUseBase)
    {
        Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, nStat);
        if (pRecord == nullptr)
            nApplied = -0;
        else
            nApplied = -BaseStat(pStatList, nStat << 16, (StatRecord *)pRecord);
    }
    else
    {
        nApplied = nValue;
    }
    sub_0000000140254130(nVersion, pStatList, nStat, nApplied, 0);
    return 1;
}

// iblis: std:c++17
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400DD5D0;
struct StatList;
struct StatRecord;
struct Unit;
void sub_0000000140283E90(unsigned char, Unit*, int);   // 0x0000000140283E90
void sub_0000000140284100(int nType, unsigned int* pValue);   // 0x0000000140284100
StatList* sub_0000000140283DB0(Unit* owner, Unit* fallback, int state, int flags);   // 0x0000000140283DB0
Record_1400DD5D0* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList *, int, StatRecord *);   // 0x000000014020BB00
void sub_000000014020E2F0(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x000000014020E2F0

struct Property_140284530
{
    int nProperty;                          // 0x00
    unsigned int nValue;                    // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

// Applies a property's fixed value to a stat (layer 0) on the item's stat list. For the three item damage and
// armour percent stats (0x10 to 0x12), or for property type 1, the item is prepared first (0x140283E90). With
// bUseBase set, the stat's current base value is taken off instead of the property's value being added.
// 0x0000000140284530
int sub_0000000140284530(uint8_t nVersion, int nType, Unit* pUnit, Unit* pItem, const Property_140284530* pProperty, int nStat, int bUseBase, int nState, int nFlags)
{
    D2_ASSERT(pProperty);
    unsigned int nValue = pProperty->nValue;
    if (!nValue)
        return 0;
    if (nStat == 0x10 || nStat == 0x11 || nStat == 0x12 || nType == 1)
        sub_0000000140283E90(nVersion, pItem, nStat);
    sub_0000000140284100(nStat, &nValue);
    StatList* pStatList = sub_0000000140283DB0(pUnit, pItem, nState, nFlags);
    D2_ASSERT(pStatList);
    int nApplied;
    if (bUseBase)
    {
        Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
        if (pRecord == nullptr)
            nApplied = -0;
        else
            nApplied = -BaseStat(pStatList, nStat << 16, (StatRecord *)pRecord);
    }
    else
    {
        nApplied = nValue;
    }
    sub_000000014020E2F0(nVersion, pStatList, nStat, nApplied, 0);
    return 1;
}

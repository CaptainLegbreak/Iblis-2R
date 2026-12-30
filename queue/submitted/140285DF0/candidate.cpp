 
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct StatRecord;
D2StatListStrc* sub_0000000140283DB0(D2UnitStrc* pOwner, D2UnitStrc* pFallback, int nState, int nFlags);   // 0x0000000140283DB0
StatRecord* STATLIST_FindStat(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int STATLIST_GetBaseStat(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
// iblis: differs the same object, seen through the types this unit names
void STATLIST_AddStat(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
// iblis: differs the same object, seen through the types this unit names

// Shifts the value of a stat that is kept in 256ths. Its body stands here (non-original): the link knew that it leaves r10 and r11 alone.
// 0x0000000140284100
static __declspec(noinline) void sub_0000000140284100(int nType, unsigned int* pValue)
{
    switch (nType)
    {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 216:
    case 217:
        *pValue <<= 8;
        break;

    case 57:
    case 58:
        return;
    }
}
__forceinline int STATLIST_GetStat(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = STATLIST_FindStat(nVersion, nStat);
    if (!pRecord)
        return 0;
    return STATLIST_GetBaseStat(pStatList, (nStat << 16) + nLayer, pRecord);
}
struct D2PropertyStrc
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};

// Gives an item three neighbouring stats of a property (a damage's lowest, highest and length), or takes them off again.
// 0x0000000140285DF0
int sub_0000000140285DF0(unsigned char nVersion, long long nArg2, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2PropertyStrc* pProperty, int nStat, int bRemove, int nState, int nFlags)
{
    const int nStat1 = nStat;
    const int nStat2 = nStat + 1;
    const int nStat3 = nStat + 2;
    unsigned int nMin = pProperty->nMin;
    unsigned int nMax = pProperty->nMax;
    unsigned int nLength = pProperty->nLayer;
    sub_0000000140284100(nStat1, &nMin);
    sub_0000000140284100(nStat2, &nMax);
    sub_0000000140284100(nStat3, &nLength);
    D2StatListStrc* pStatList = sub_0000000140283DB0(pUnit, pItem, nState, nFlags);
    D2_ASSERT(pStatList);
    if (bRemove)
    {
        nMin = -STATLIST_GetStat(nVersion, pStatList, nStat1, 0);
        nMax = -STATLIST_GetStat(nVersion, pStatList, nStat2, 0);
        nLength = -STATLIST_GetStat(nVersion, pStatList, nStat3, 0);
    }
    STATLIST_AddStat(nVersion, pStatList, nStat1, nMin, 0);
    STATLIST_AddStat(nVersion, pStatList, nStat2, nMax, 0);
    STATLIST_AddStat(nVersion, pStatList, nStat3, nLength, 0);
    if (nStat == 0x39)
        STATLIST_AddStat(nVersion, pStatList, 0x146, 1, 0);
    return 1;
}

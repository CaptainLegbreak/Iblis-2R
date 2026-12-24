#include "D2Assert.h"

struct D2StatListStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
    char pad24[0x68 - 0x24];
    D2StatListStrc* pPrevLink;              // 0x68
};

struct D2StatListExStrc
{
    char pad00[0x1C];
    int dwFlags;                            // 0x1C
    char pad20[0x90 - 0x20];
    D2StatListStrc* pMyLastList;            // 0xD0
    D2StatListStrc* pMyStats;               // 0xD8
};

struct Unit_1400AE410
{
    char pad000[0x88];
    D2StatListExStrc* pStatListEx;          // 0x88
    char pad090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

struct sub_000000014020D770_Data;
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, sub_000000014020D770_Data* pStatList);   // 0x000000014020D610
// iblis: differs its definition names the stat list type List, declared here as other callers do
void sub_0000000140238EB0(Unit_1400AE410* pUnit, const char* szText, int nArg);   // 0x0000000140238EB0
// iblis: differs the unit is this unit's own record type; the other declarations call it Unit

// The unit's stat list for state 54, searched in its own lists and then its stats.
static D2StatListStrc* FindState54(D2StatListExStrc* pStatListEx)
{
    for (D2StatListStrc* pList = pStatListEx->pMyLastList; pList; pList = pList->pPrevLink)
    {
        if (pList->dwStateNo == 54)
            return pList;
    }
    for (D2StatListStrc* pList = pStatListEx->pMyStats; pList; pList = pList->pPrevLink)
    {
        if (pList->dwStateNo == 54)
            return pList;
    }
    return nullptr;
}

// Removes state 54 from a unit with an extended stat list: ends the state, frees its stat list, then refreshes.
// 0x00000001400AE410
void sub_00000001400AE410(Unit_1400AE410* pUnit)
{
    D2_ASSERT(pUnit);
    unsigned char nVersion = pUnit->nVersion;
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx || pStatListEx->dwFlags >= 0)
        return;
    D2StatListStrc* pList = FindState54(pStatListEx);
    if (!pList)
        return;
    sub_00000001402554A0((D2UnitStrc*)pUnit, 54, 0);
    sub_000000014020D2B0(pUnit->nVersion, pList);
    if (pList->dwFlags >= 0)
        STATLIST_FreeStatList(nVersion, (sub_000000014020D770_Data*)pList);
    sub_0000000140238EB0(pUnit, "", 0);
}

// Adapted from Iblis-Codex UNITS_SetOverlay (1.14d, Source/D2Common/Units/Units.cpp) and D2MOO (MIT).
// UNITS_GetDataSet and UNITS_GetStatListEx are this file's accessors; the compiler inlines them as the original does.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2StatListStrc;
struct D2StatListExStrc;

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    unsigned int dwUnitId;                           // +0x08
    char _unk0x0C[0x7C];
    D2StatListExStrc* pStatListEx;                   // +0x88
    char _unk0x90[0x12D];
    unsigned char nDataSet;                          // +0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x1230];
    unsigned long long nOverlayRecords;              // +0x1230
};

void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
void sub_00000001402F3020(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, int nLayer);   // 0x00000001402F3020
D2StatListStrc* sub_00000001402F5810(D2UnitStrc* pUnit, int nFlag);   // 0x00000001402F5810
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void sub_00000001402F7BC0(D2UnitStrc* pUnit);   // 0x00000001402F7BC0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the caller zero-extends the data set byte at the call (movzx ecx, bpl)
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x000000014034A0E0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
#line 88 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->nDataSet;
    return 0;
}

// 0x000000014034B870
D2StatListExStrc* UNITS_GetStatListEx(D2UnitStrc* pUnit)
{
#line 830 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->pStatListEx;
}

// 0x0000000140349020
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
#line 4495 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(nOverlay >= 0 && nOverlay < NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nOverlayRecords));
    if (nOverlay < 0 || nOverlay >= NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nOverlayRecords))
    {
        return;
    }

    D2StatListStrc* pStatList = sub_00000001402F5810(pUnit, 0x80);
    if (!pStatList)
    {
        if (!UNITS_GetStatListEx(pUnit))
        {
            return;
        }

        pStatList = STATLIST_AllocStatList(0x80, 0, pUnit->dwUnitType, pUnit->dwUnitId);
        STATLIST_MergeStatLists(pUnit, pStatList, 1);
    }

    sub_00000001402F7BC0(pUnit);
    sub_00000001402F3020(UNITS_GetDataSet(pUnit), pStatList, 0xB2, (unsigned short)nOverlay, nLayer);
    UNITROOM_RefreshUnit(pUnit);
}

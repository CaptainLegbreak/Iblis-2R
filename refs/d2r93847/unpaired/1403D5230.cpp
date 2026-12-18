#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

D2StatListStrc* sub_00000001402F5B80(D2UnitStrc* pUnit, int nState, unsigned int nFlags); // 0x00000001402F5B80
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType); // 0x00000001402F2CB0
void STATLIST_SetState(D2StatListStrc* list, int state); // 0x00000001402F72F0
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID); // 0x00000001402F7300
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int); // 0x000000014034A330

// 0x00000001403D5230
D2StatListStrc* ITEMMODS_GetOrCreateStatList(D2UnitStrc* pOwner, D2UnitStrc* hItem, int nState, unsigned int nFlags)
{
    D2StatListStrc* pList;
    if (pOwner)
    {
        pList = sub_00000001402F5B80(pOwner, nState, nFlags);
        if (!pList)
        {
#line 482 "D2Common\\src\\Items\\ItemMods.cpp"
            pList = STATLIST_AllocStatList(nFlags, 0, 4, UNITS_GetUnitId(pOwner, __FILE__, __LINE__));
            STATLIST_MergeStatLists(pOwner, pList, 1);
            STATLIST_SetState(pList, nState);
        }
    }
    else
    {
        pList = sub_00000001402F5B80(hItem, nState, nFlags);
        if (!pList)
        {
#line 493 "D2Common\\src\\Items\\ItemMods.cpp"
            pList = STATLIST_AllocStatList(nFlags, 0, 4, UNITS_GetUnitId(hItem, __FILE__, __LINE__));
            STATLIST_MergeStatLists(hItem, pList, 1);
            STATLIST_SetState(pList, nState);
        }
    }
#line 498 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pList);
    return pList;
}

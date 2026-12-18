// Based on Iblis-Codex ITEM_ClearUninterruptableState (Source/D2Client/UNIT/Item.cpp).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

enum { STATE_UNINTERRUPTABLE = 0x36 };

unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit);                                        // 0x000000014034A0E0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);          // 0x00000001402F5940
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);                              // 0x00000001403354C0
void sub_00000001402F7920(D2UnitStrc* pUnit, D2StatListStrc* pStatList);                       // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);                 // 0x00000001402F4180
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);                   // 0x0000000140350B40

// 0x00000001401C6A40
void ITEM_ClearUninterruptableState(D2UnitStrc* hItem)
{
    const unsigned char nDataFlag = UNITS_GetDataSet(hItem);
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(hItem, STATE_UNINTERRUPTABLE);
    if (pStatList)
    {
        STATES_ToggleState(hItem, STATE_UNINTERRUPTABLE, 0);
        sub_00000001402F7920(hItem, pStatList);
        sub_00000001402F4180(nDataFlag, pStatList);
#line 3240 "D2Client\\src\\Unit\\Item.cpp"
        sub_0000000140350B40(hItem, __FILE__, __LINE__);
    }
}

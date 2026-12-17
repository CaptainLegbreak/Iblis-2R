// 0x00000001403354C0  D2Common\src\Stats\States.cpp
// From Iblis-Codex's STATES_ToggleState (1.14d 0x00639DB0). D2R asserts the state id against the unit's
// data set first and narrows the 64-bit record count with Fog's NarrowCast.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DataTables
{
    unsigned char unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);  // 0x0000000140300A90
void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402F7EA0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001403354C0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
#line 20 "D2Common\\src\\Stats\\States.cpp"
    D2_ASSERT(nState >= 0 && nState < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount));
    if (nState >= 0 && nState < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount))
    {
        STATLIST_ToggleState(pUnit, nState, bSet);
        UNITROOM_RefreshUnit(pUnit);
    }
}

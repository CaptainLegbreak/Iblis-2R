// 0x00000001403351B0  D2Common\src\Stats\States.cpp
// From Iblis-Codex's STATES_CheckState. D2R reads the type through UNITS_GetUnitType, asserts the state
// id against the unit's data set, and narrows the 64-bit record count with Fog's NarrowCast.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2DataTables
{
    unsigned char unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);  // 0x0000000140300A90
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F6220

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001403351B0
int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
#line 46 "D2Common\\src\\Stats\\States.cpp"
        D2_ASSERT(nState >= 0 && nState < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount));
        if (nState >= 0 && nState < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount))
        {
            return STATLIST_CheckState(pUnit, nState);
        }
        break;
    }

    return 0;
}

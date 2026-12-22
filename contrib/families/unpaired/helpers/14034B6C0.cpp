#include "D2Assert.h"
struct D2UnitStrc
{
    char pad00[0x12C];
    int nCastId;                            // +0x12C
};
// 93847: 0x000000014034B6C0 (no function here; every other marker is this build's)
int GetUnitCastId(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nCastId;
}

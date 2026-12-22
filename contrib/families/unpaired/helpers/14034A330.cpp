#include "D2Assert.h"
struct D2UnitStrc
{
    char pad00[0x8];
    unsigned int dwUnitId;                  // +0x08
};
// 93847: 0x000000014034A330 (no function here; every other marker is this build's)
unsigned int UNITS_GetUnitId(const D2UnitStrc* pUnit, const char* szFile, int nLine)
{
    return pUnit ? pUnit->dwUnitId : 0xFFFFFFFFu;
}

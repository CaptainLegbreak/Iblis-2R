#include "D2Assert.h"
struct D2UnitStrc
{
    char pad00[0x4C];
    int nSeqFramePrecise;                   // +0x4C
};
// 93847: 0x0000000140349530 (no function here; every other marker is this build's)
int UNITS_GetSequenceFrame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nSeqFramePrecise >> 8;
}

#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x0000000140349560
int UNITS_GetCurrentSequenceFrame(const D2UnitStrc* pUnit)
{
#line 1090 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->nSeqCurrentFramePrecise >> 8;
}


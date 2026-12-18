#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034D8C0
void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames)
{
#line 1408 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->dwFrameCountPrecise = static_cast<int>(static_cast<unsigned int>(nFrames) << 8);
}


#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x0000000140349E30
int UNITS_GetActionFrame(const D2UnitStrc* pUnit)
{
#line 1368 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return static_cast<unsigned char>(pUnit->_unk0x68[2]);
}


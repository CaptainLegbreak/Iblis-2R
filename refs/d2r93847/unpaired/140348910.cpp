#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x0000000140348910
void UNITS_ClearActionFrame(D2UnitStrc* pUnit)
{
#line 1359 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->_unk0x68[2] = 0;
}


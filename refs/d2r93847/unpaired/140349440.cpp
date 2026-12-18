#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x0000000140349440
unsigned char UNITS_GetActNumber(const D2UnitStrc* pUnit)
{
#line 343 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return static_cast<unsigned char>(pUnit->_unk0x18[0]);
}


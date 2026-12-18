#include "D2Assert.h"
#include "D2R/Structs.h"

struct D2DrlgActStrc;
extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

// 0x000000014034A1A0
D2DrlgActStrc* UNITS_GetDrlgAct(const D2UnitStrc* pUnit)
{
#line 352 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2DrlgActStrc* pAct;
    memcpy(&pAct, pUnit->_unk0x18 + 8, sizeof(pAct));
    return pAct;
}


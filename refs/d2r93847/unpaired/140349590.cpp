#include "D2Assert.h"
#include "D2R/Structs.h"

extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

// 0x0000000140349590
int UNITS_GetAnimationSpeed(const D2UnitStrc* pUnit)
{
#line 1109 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    short nSpeed;
    memcpy(&nSpeed, pUnit->_unk0x68, sizeof(nSpeed));
    return nSpeed;
}


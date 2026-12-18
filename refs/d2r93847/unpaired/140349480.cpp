#include "D2Assert.h"
#include "D2R/Structs.h"

struct D2AnimDataRecordStrc;

extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

// 0x0000000140349480
D2AnimDataRecordStrc* UNITS_GetAnimData(const D2UnitStrc* pUnit)
{
#line 2398 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2AnimDataRecordStrc* pAnimData;
    memcpy(&pAnimData, pUnit->_unk0x68 + 8, sizeof(pAnimData));
    return pAnimData;
}


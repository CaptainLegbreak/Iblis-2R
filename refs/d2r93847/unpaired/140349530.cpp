#include "D2Assert.h"
#include "D2R/Structs.h"

extern "C" void* memcpy(void*, const void*, decltype(sizeof(0)));
#pragma intrinsic(memcpy)

// 0x0000000140349530
int UNITS_GetSequenceFrame(const D2UnitStrc* pUnit)
{
#line 1072 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    int nSeqFrame;
    memcpy(&nSeqFrame, pUnit->_unk0x48 + 4, sizeof(nSeqFrame));
    return nSeqFrame >> 8;
}


#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char padding[0x54];
    unsigned int dwSeqSpeed;
};

// 0x000000014034D9E0
void UNITS_SetSequenceSpeed(D2UnitStrc* pUnit, int nSpeed)
{
#line 1081 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->dwSeqSpeed = static_cast<unsigned int>(nSpeed) << 8;
}

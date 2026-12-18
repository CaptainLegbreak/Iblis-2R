#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char pad0000[0x5C];
    int nCurrentFramePrecise;
    int nPreviousFramePrecise;
};

// 0x000000014034F540
bool UNITS_HasCrossedAnimationFrame(const D2UnitStrc* pUnit, int nFrame)
{
#line 4168 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return (pUnit->nPreviousFramePrecise >> 8) < nFrame &&
           (pUnit->nCurrentFramePrecise >> 8) >= nFrame;
}

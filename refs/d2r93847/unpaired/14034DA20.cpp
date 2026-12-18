#include "D2Assert.h"

// The current shared layout has not named the mirror slot at 0x60.
struct D2UnitStrc
{
    unsigned char pad0[0x5C];
    int nSeqCurrentFramePrecise;
    int nSeqCurrentFrameMirror;
};

// 0x000000014034DA20
void UNITS_SetCurrentSequenceFrame(D2UnitStrc* pUnit, int nFrame)
{
#line 1099 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    const int nPreciseFrame = static_cast<int>(static_cast<unsigned int>(nFrame) << 8);
    pUnit->nSeqCurrentFramePrecise = nPreciseFrame;
    pUnit->nSeqCurrentFrameMirror = nPreciseFrame;
}


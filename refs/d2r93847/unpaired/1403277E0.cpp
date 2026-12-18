// Drlg.cpp: bit 0 of the level's flags (+0x110), asserting the level. Written from the disassembly.
#include "D2Assert.h"

struct D2DrlgLevelStrc
{
    char _unk0x000[0x110];
    unsigned int dwFlags;                            // +0x110
};

// 0x00000001403277E0
unsigned int sub_00000001403277E0(D2DrlgLevelStrc* pLevel)
{
#line 1213 "D2Common\\src\\Drlg\\Drlg.cpp"
    D2_ASSERT(pLevel);
    return pLevel->dwFlags & 1;
}

// Reads the pointer at +0x58 of the object held at +0xA8, asserting that object exists. Written from the
// disassembly.
#include "D2Assert.h"

struct sub_00000001403E17A0_Inner
{
    char _unk0x00[0x58];
    void* p58;                                       // +0x58
};

struct sub_00000001403E17A0_Outer
{
    char _unk0x00[0xA8];
    sub_00000001403E17A0_Inner* pInner;              // +0xA8
};

// 0x00000001403E17A0
void* sub_00000001403E17A0(sub_00000001403E17A0_Outer* pOuter)
{
    sub_00000001403E17A0_Inner* pInner = pOuter->pInner;
#line 775 "D2Common\\src\\Drlg\\DrlgLogic.cpp"
    D2_ASSERT(pInner);
    return pInner->p58;
}

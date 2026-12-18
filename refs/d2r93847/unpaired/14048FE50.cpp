// The head of the unit's timer list (+0x148), asserting the unit. Written from the disassembly.
#include "D2Assert.h"

struct D2TimerStrc;

struct D2UnitStrc
{
    char _unk0x00[0x148];
    D2TimerStrc* pTimer;                             // +0x148
};

// 0x000000014048FE50
D2TimerStrc* sub_000000014048FE50(D2UnitStrc* pUnit)
{
#line 1940 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
        return nullptr;
    return pUnit->pTimer;
}

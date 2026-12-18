#include "D2Assert.h"

struct D2HoverTextStrc;

struct D2UnitStrc
{
    char _unk0x00[0xF8];
    D2HoverTextStrc* pHoverText;                     // +0xF8
};

// 0x0000000140349830
D2HoverTextStrc* UNITS_GetHoverText(D2UnitStrc* pUnit)
{
#line 184 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
        return nullptr;
    return pUnit->pHoverText;
}

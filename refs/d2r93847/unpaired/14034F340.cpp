// 0x000000014034F340  D2Common\src\Units\Units.cpp
// D2R-only setter: stores a 64-bit clock value in unit +0x138 (read by 0x14034B990, which compares it to the clock
// 0x14120D720 and does nothing inside the window). Shape as Iblis-Codex's assert-then-store setters in Units.cpp.
#include "D2Assert.h"

struct D2UnitStrc
{
    char _unk0x00[0x138];
    unsigned __int64 nTimestamp;    // +0x138
};

// 0x000000014034F340
void sub_000000014034F340_SetTimestamp(D2UnitStrc* pUnit, unsigned __int64 nTimestamp)
{
#line 983 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    pUnit->nTimestamp = nTimestamp;
}

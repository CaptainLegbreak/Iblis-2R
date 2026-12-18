// ProcessOnlineBVT.cpp: asserts that the local player unit exists and is an Amazon (class 0).
#include "D2Assert.h"

struct D2UnitStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860

// 0x000000014026FD20
void sub_000000014026FD20(void* pTest)
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
#line 222 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(pPlayer);
#line 223 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
    D2_ASSERT(UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__) == 0);
}

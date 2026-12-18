// ProcessAbilitiesBVT.cpp: refreshes the test item (unit type 4) by its id, asserts it is gone, and asserts the
// test player's stat 28 is at least 1000.
#include "D2Assert.h"

struct D2UnitStrc;

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0
extern D2UnitStrc* g_0000000142A98DB8;   // 0x0000000142A98DB8
extern int g_0000000142A98DC8;   // 0x0000000142A98DC8

// 0x0000000140261310
void sub_0000000140261310(void* pTest)
{
    g_0000000142A98DB8 = sub_000000014009A5D0_FindUnit(g_0000000142A98DC8, 4);
#line 195 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(!g_0000000142A98DB8);
#line 196 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98DB0, 28, 0) >= 1000);
}

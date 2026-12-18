// ProcessAbilitiesBVT.cpp: asserts the test player's stat 4 is 4 and stat 0 is one more than the value saved
// at 0x142A98F2C.
#include "D2Assert.h"

struct D2UnitStrc;

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0
extern int g_0000000142A98F2C;   // 0x0000000142A98F2C

// 0x00000001402612A0
void sub_00000001402612A0(void* pTest)
{
#line 282 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98DB0, 4, 0) == 4);
#line 283 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98DB0, 0, 0) == g_0000000142A98F2C + 1);
}

// ProcessGameSystemsBVT.cpp: asserts the test item's durability (stat 72) is at its maximum (0x1402F4B60) and the
// test player's stat 14 (gold) is below 9000.
#include "D2Assert.h"

struct D2UnitStrc;

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4B60(D2UnitStrc* pItem);   // 0x00000001402F4B60
extern D2UnitStrc* g_0000000142A98C70;   // 0x0000000142A98C70
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78

// 0x0000000140255650
void sub_0000000140255650(void* pTest)
{
#line 474 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98C78, 72, 0) == sub_00000001402F4B60(g_0000000142A98C78));
#line 475 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(g_0000000142A98C70, 14, 0) < 9000);
}

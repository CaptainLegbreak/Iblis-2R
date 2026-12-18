// ProcessGameSystemsBVT.cpp: finds the test item by its id (unit type 4) and asserts it exists and that
// 0x140388E30 accepts it for the object at 0x142A98C98.
#include "D2Assert.h"

struct D2UnitStrc;

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int sub_0000000140388E30(void* pObject, D2UnitStrc* pItem);   // 0x0000000140388E30
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78
extern int g_0000000142A98C88;   // 0x0000000142A98C88
extern void* g_0000000142A98C98;   // 0x0000000142A98C98

// 0x0000000140253B20
void sub_0000000140253B20(void* pTest)
{
    g_0000000142A98C78 = sub_000000014009A5D0_FindUnit(g_0000000142A98C88, 4);
#line 187 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(g_0000000142A98C78);
#line 188 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(sub_0000000140388E30(g_0000000142A98C98, g_0000000142A98C78));
}

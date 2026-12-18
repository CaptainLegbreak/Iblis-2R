// ProcessGameSystemsBVT.cpp: refreshes the test item (unit type 4) by its id, asserts it is the player's cursor
// item, and sends command 0x18 for it (0x1400EC7D0, last argument 0).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001400EC7D0(unsigned char nCommand, int nUnitId, int nArg2, int nArg3, int nArg4);   // 0x00000001400EC7D0
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78
extern int g_0000000142A98C88;   // 0x0000000142A98C88
extern D2InventoryStrc* g_0000000142A98C98;   // 0x0000000142A98C98

// 0x00000001402586A0
void sub_00000001402586A0(void* pTest)
{
    g_0000000142A98C78 = sub_000000014009A5D0_FindUnit(g_0000000142A98C88, 4);
#line 498 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(INVENTORY_GetCursorItem(g_0000000142A98C98) == g_0000000142A98C78);
#line 499 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    sub_00000001400EC7D0(0x18, UNITS_GetUnitId(g_0000000142A98C78, __FILE__, __LINE__), 0, 0, 0);
}

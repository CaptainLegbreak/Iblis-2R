// ProcessGameSystemsBVT.cpp: finds item class 306 around the test player (kept at 0x142A98C78) and asserts it
// exists, is not the cursor item and is not accepted by 0x140388E30 for the player's inventory.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2InventoryStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70
int sub_0000000140388E30(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140388E30
extern D2UnitStrc* g_0000000142A98C70;   // 0x0000000142A98C70
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78
extern D2InventoryStrc* g_0000000142A98C98;   // 0x0000000142A98C98

// 0x0000000140253640
void sub_0000000140253640(void* pTest)
{
    g_0000000142A98C78 = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(g_0000000142A98C70), 4, 306);
#line 90 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(g_0000000142A98C78);
#line 91 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(INVENTORY_GetCursorItem(g_0000000142A98C98) != g_0000000142A98C78);
#line 92 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(!sub_0000000140388E30(g_0000000142A98C98, g_0000000142A98C78));
}

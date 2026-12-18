// ProcessAbilitiesBVT.cpp: finds the object of class 59 (type 2) around the test player (0x142A98F80, id kept at
// 0x142A98F88), asserts it exists, passes it to 0x1400F1A60, has the player operate it (unit action 0x41) and
// calls 0x1400915A0.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001400F1A60(int nArg, D2UnitStrc* pItem);   // 0x00000001400F1A60
void UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pUnit, int nType, int nUnitId);   // 0x00000001400FABE0
void sub_00000001400915A0();   // 0x00000001400915A0
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0
extern D2UnitStrc* g_0000000142A98F80;   // 0x0000000142A98F80
extern int g_0000000142A98F88;   // 0x0000000142A98F88

// 0x0000000140262130
void sub_0000000140262130(void* pTest)
{
    g_0000000142A98F80 = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(g_0000000142A98DB0), 2, 59);
#line 437 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(g_0000000142A98F80);
#line 438 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    g_0000000142A98F88 = UNITS_GetUnitId(g_0000000142A98F80, __FILE__, __LINE__);
    sub_00000001400F1A60(0, g_0000000142A98F80);
    UNITMODE_DoUnitAction(0x41, g_0000000142A98DB0, 2, g_0000000142A98F88);
    sub_00000001400915A0();
}

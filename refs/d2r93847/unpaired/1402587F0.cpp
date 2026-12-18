// ProcessGameSystemsBVT.cpp: takes the local player (0x142A98C70), finds item class 306 around it (0x142A98C78,
// id kept at 0x142A98C88), asserts it exists, passes it to 0x1400F1A60, has the player pick it up (unit action
// 0x16) and calls 0x1400915A0.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_00000001400F1A60(int nArg, D2UnitStrc* pItem);   // 0x00000001400F1A60
void UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pUnit, int nType, int nUnitId);   // 0x00000001400FABE0
void sub_00000001400915A0();   // 0x00000001400915A0
extern D2UnitStrc* g_0000000142A98C70;   // 0x0000000142A98C70
extern D2UnitStrc* g_0000000142A98C78;   // 0x0000000142A98C78
extern int g_0000000142A98C88;   // 0x0000000142A98C88

// 0x00000001402587F0
void sub_00000001402587F0(void* pTest)
{
    g_0000000142A98C70 = sub_000000014009A480(sub_000000014008B2D0());
    g_0000000142A98C78 = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(g_0000000142A98C70), 4, 306);
#line 113 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(g_0000000142A98C78);
#line 114 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    g_0000000142A98C88 = UNITS_GetUnitId(g_0000000142A98C78, __FILE__, __LINE__);
    sub_00000001400F1A60(0, g_0000000142A98C78);
    UNITMODE_DoUnitAction(0x16, g_0000000142A98C70, 4, g_0000000142A98C88);
    sub_00000001400915A0();
}

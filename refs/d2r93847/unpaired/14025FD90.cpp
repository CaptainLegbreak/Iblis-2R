// ProcessAbilitiesBVT.cpp: asserts the test player stands outside town and that no object of class 59 (type 2) is in
// the rooms around it (the result is kept at 0x142A98F80).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0
extern D2UnitStrc* g_0000000142A98F80;   // 0x0000000142A98F80

static inline bool sub_000000014025FD90_IsOutOfTown(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return false;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    return pRoom && !sub_00000001402F0750(pRoom);
}

// 0x000000014025FD90
void sub_000000014025FD90(void* pTest)
{
#line 460 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(sub_000000014025FD90_IsOutOfTown(g_0000000142A98DB0));
    g_0000000142A98F80 = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(g_0000000142A98DB0), 2, 59);
#line 462 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(!g_0000000142A98F80);
}

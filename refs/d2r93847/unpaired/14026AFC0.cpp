// 0x000000014026AFC0  Source/D2Client/Game/BVT/ProcessBarbarianBVT.cpp
// D2R-only build verification test step (barbarian): finds the monster of class 5 next to the local player and asserts
// that the step's check (0x140248870 on the step's +0x08 value) holds, that the monster is below its maximum life,
// and that 0x14026B830 holds for the player and the monster.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2BvtStepStrc
{
    char _unk0x00[0x8];
    int nValue;                                      // +0x08
};

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
bool sub_0000000140248870(int nValue);   // 0x0000000140248870
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
bool sub_000000014026B830(D2UnitStrc* pPlayer, D2UnitStrc* pMonster);   // 0x000000014026B830

// 0x000000014026AFC0
void sub_000000014026AFC0(D2BvtStepStrc* pStep)
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    D2UnitStrc* pMonster = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(pPlayer), 1, 5);
#line 83 "D2Client\\src\\Game\\BVT\\ProcessBarbarianBVT.cpp"
    D2_ASSERT(sub_0000000140248870(pStep->nValue));
#line 85 "D2Client\\src\\Game\\BVT\\ProcessBarbarianBVT.cpp"
    D2_ASSERT(STATLIST_UnitGetStatValue(pMonster, 6, 0) < sub_00000001402F4D20(pMonster));
#line 87 "D2Client\\src\\Game\\BVT\\ProcessBarbarianBVT.cpp"
    D2_ASSERT(sub_000000014026B830(pPlayer, pMonster));
}

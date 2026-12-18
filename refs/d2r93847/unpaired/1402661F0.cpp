// ProcessCombatBVT.cpp: the local player picks up (unit action 0x16) the gold pile ('gld ' item) lying in the
// rooms around it.

struct D2UnitStrc;
struct D2ActiveRoomStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int sub_00000001401807D0(unsigned int dwCode);   // 0x00000001401807D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId);   // 0x00000001403B24B0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void UNITMODE_DoUnitAction(int nAction, D2UnitStrc* pUnit, int nType, int nUnitId);   // 0x00000001400FABE0

// 0x00000001402661F0
void sub_00000001402661F0()
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    const int nGoldClassId = sub_00000001401807D0(' dlg');
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    D2UnitStrc* pGold = UNITFINDS_FindUnitInNeighboredRooms(pRoom, 4, nGoldClassId);
#line 86 "D2Client\\src\\Game\\BVT\\ProcessCombatBVT.cpp"
    UNITMODE_DoUnitAction(0x16, pPlayer, 4, UNITS_GetUnitId(pGold, __FILE__, __LINE__));
}

// ProcessBBEFunctionsBVT.cpp: finds item class 306 in the rooms around the local player, remembers its id
// (0x142367688), passes it to 0x1400F1A60, has the player pick it up (unit action 0x16) and calls 0x1400915A0.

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
extern int g_0000000142367688;   // 0x0000000142367688

// 0x0000000140275340
void sub_0000000140275340()
{
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    D2UnitStrc* pItem = UNITFINDS_FindUnitInNeighboredRooms(UNITS_GetRoom(pPlayer), 4, 306);
#line 283 "D2Client\\src\\Game\\BVT\\ProcessBBEFunctionsBVT.cpp"
    g_0000000142367688 = UNITS_GetUnitId(pItem, __FILE__, __LINE__);
    sub_00000001400F1A60(0, pItem);
    UNITMODE_DoUnitAction(0x16, pPlayer, 4, g_0000000142367688);
    sub_00000001400915A0();
}

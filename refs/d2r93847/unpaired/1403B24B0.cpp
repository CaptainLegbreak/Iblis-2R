// 0x00000001403B24B0  D2Common\src\Units\UnitFinds.cpp
// From Iblis-Codex's UNITFINDS_FindUnitInNeighboredRooms; D2R walks rooms and units through accessors.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc;

void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);                                   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860

// 0x00000001403B24B0
D2UnitStrc* UNITFINDS_FindUnitInNeighboredRooms(D2ActiveRoomStrc* hRoom, int nUnitType, int nClassId)
{
#line 48 "D2Common\\src\\Units\\UnitFinds.cpp"
    D2_ASSERT(hRoom);
    D2ActiveRoomStrc** ppRoomList;
    int nNumRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(hRoom, &ppRoomList, &nNumRooms);
    for (int i = 0; i < nNumRooms; ++i)
    {
        for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pUnit; pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
        {
#line 59 "D2Common\\src\\Units\\UnitFinds.cpp"
            if (UNITS_GetUnitType(pUnit) == nUnitType && UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == nClassId)
                return pUnit;
        }
    }
    return nullptr;
}

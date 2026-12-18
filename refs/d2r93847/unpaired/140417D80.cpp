// 0x0000000140417D80  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): removes every unit the filter accepts from the room and its neighbours (0x1402EFDE0): a
// missile (type 3) is first reported to the player's client (0x14047E9D0) when there is a player, any other unit is
// cleared from its room's records by type and id (0x1402EF4D0); then the unit leaves the room (0x140348B00,
// 0x14038EFE0), and items (0x14043EC10) and missiles (0x14048FAA0) are freed. Always returns 1.
struct D2UnitStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc;

void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047E9D0(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014047E9D0
void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
// iblis: differs (room, unit type, unit id): this caller passes all three
void sub_0000000140348B00(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_000000014043EC10(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x000000014043EC10
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0

// 0x0000000140417D80
int sub_0000000140417D80(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pUnused, int (*pfFilter)(D2UnitStrc*), D2UnitStrc* pPlayer)
{
    int nRooms;
    D2ActiveRoomStrc** ppRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        D2UnitStrc* pNext;
        D2ActiveRoomStrc* pAdjacentRoom = ppRooms[i];
        D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(pAdjacentRoom);
        for (; pUnit; pUnit = pNext)
        {
            pNext = sub_000000014034B4A0_GetRoomNext(pUnit);
            if (!pfFilter(pUnit))
            {
                continue;
            }

            if (UNITS_GetUnitType(pUnit) == 3)
            {
                if (pPlayer)
                {
                    sub_000000014047E9D0(SUNIT_GetClientFromPlayer(pPlayer), pUnit);
                }
            }
            else
            {
#line 728 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
                const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
                const int nUnitType = UNITS_GetUnitType(pUnit);
                D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
                sub_00000001402EF4D0(pUnitRoom, nUnitType, nUnitId);
            }

            sub_0000000140348B00(pUnit);
            UNITROOM_RemoveUnitFromRoom(pUnit);
            if (UNITS_GetUnitType(pUnit) == 4)
            {
                sub_000000014043EC10(pGame, pUnit);
            }

            if (UNITS_GetUnitType(pUnit) == 3)
            {
                sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pUnit);
            }
        }
    }

    return 1;
}

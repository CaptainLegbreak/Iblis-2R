// 0x0000000140411280  Source/D2Game/Player/PlrMsgCheats.cpp
// The "endinteraction" cheat handler (D2R-only): picks up every item lying in the player's room (0x140471950, to the
// inventory). Handler signature as the cheat table's other entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_0000000140471950(D2UnitStrc* pPlayer, int nItemId, bool bToInventory, int nDistance, bool bArg5, bool bArg6);   // 0x0000000140471950

// 0x0000000140411280
int PLRMSGCHEATS_CheatEndinteraction(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(UNITS_GetRoom(pPlayer));
    while (pUnit)
    {
        D2UnitStrc* pNext = sub_000000014034B4A0_GetRoomNext(pUnit);
        if (UNITS_GetUnitType(pUnit) == 4)
        {
#line 1361 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
            sub_0000000140471950(pPlayer, UNITS_GetUnitId(pUnit, __FILE__, __LINE__), true, 4, true, false);
        }
        pUnit = pNext;
    }

    return 1;
}

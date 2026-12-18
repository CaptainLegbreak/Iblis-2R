// 0x00000001404673B0  Source/D2Game/Missiles/MissMode.cpp
// A missile function D2R added: flags the missile (0x1403BD920), runs 0x1405497D0 on its room when quest event 36
// applies (0x140517410), and marks the room as holding a portal.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

void sub_00000001403BD920(D2UnitStrc* pMissile, unsigned char bSet);   // 0x00000001403BD920
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_0000000140517410(D2GameStrc* pGame, int nQuestId);   // 0x0000000140517410
void sub_00000001405497D0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2UnitStrc* pMissile);   // 0x00000001405497D0
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530

// 0x00000001404673B0
void sub_00000001404673B0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    sub_00000001403BD920(pMissile, 1);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
    if (sub_0000000140517410(pGame, 36))
    {
        sub_00000001405497D0(pGame, pRoom, pMissile);
    }

    DUNGEON_ToggleHasPortalFlag(pRoom, 1);
}

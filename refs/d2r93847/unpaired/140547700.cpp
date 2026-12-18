// 0x0000000140547700  Source/D2Game/Quests/a5q2.cpp
// Based on Iblis-Codex ACT5Q2_IsMonsterNearby (Source/D2Game/QUESTS/a5q2.cpp): whether a monster 434 in its death mode
// (12) is in a room next to the unit (in a game of type 3 without a unit, the first client's player; else the default
// unit). D2R reaches room units and the monster's class and mode through accessors.

struct D2UnitStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x101];
    unsigned char nGameType;                         // +0x101
};

D2ClientStrc* CLIENTS_GetFirstClient(D2GameStrc* pGame);   // 0x0000000140484D70
D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient, int bWarn);   // 0x0000000140484C90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60

// 0x0000000140547700
int ACT5Q2_IsMonsterNearby(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pDefault)
{
    if (!pUnit)
    {
        if (pGame->nGameType == 3)
        {
            D2ClientStrc* pClient = CLIENTS_GetFirstClient(pGame);
            if (pClient)
            {
                pUnit = CLIENTS_GetPlayerFromClient(pClient, 0);
            }
        }
        if (!pUnit)
        {
            pUnit = pDefault;
        }
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    D2ActiveRoomStrc** ppRoomList;
    int nNumRooms;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nNumRooms);
    for (unsigned int i = 0; i < (unsigned int)nNumRooms; ++i)
    {
        for (D2UnitStrc* pTarget = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pTarget; pTarget = sub_000000014034B4A0_GetRoomNext(pTarget))
        {
#line 1163 "D2Game\\src\\Quests\\a5q2.cpp"
            if (UNITS_GetUnitType(pTarget) == 1 && UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__) == 0x1B2 && UNITS_GetUnitMode(pTarget) == 12)
            {
                return 1;
            }
        }
    }

    return 0;
}

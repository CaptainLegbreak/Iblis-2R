// 0x0000000140535C60  Source/D2Game/Game/Game.cpp
// D2R: tells every client whose room is next to the unit's room about the unit (0x140479090 with the client's
// player). Paired by its callees with Iblis-Codex's client walkers; the body is from the disassembly.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;

D2ClientStrc* CLIENTS_GetFirstClient(D2GameStrc* pGame);   // 0x0000000140484D70
D2ClientStrc* CLIENTS_GetNext(D2ClientStrc* pClient);   // 0x0000000140484FD0
D2ActiveRoomStrc* sub_0000000140485100(D2ClientStrc* pClient);   // 0x0000000140485100
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient, int bWarn);   // 0x0000000140484C90
void sub_0000000140479090(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nArg);   // 0x0000000140479090

// 0x0000000140535C60
void sub_0000000140535C60(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ClientStrc* pClient = CLIENTS_GetFirstClient(pGame);
    if (!pClient)
    {
        return;
    }

    D2ClientStrc* pNext = CLIENTS_GetNext(pClient);
    while (true)
    {
        D2ActiveRoomStrc** ppRoomList = nullptr;
        int nNumRooms = 0;
        D2ActiveRoomStrc* pClientRoom = sub_0000000140485100(pClient);
        if (pClientRoom)
        {
            DUNGEON_GetAdjacentRoomsListFromRoom(pClientRoom, &ppRoomList, &nNumRooms);
        }

        D2ActiveRoomStrc** const ppRoomEnd = ppRoomList + (unsigned int)nNumRooms;
        for (D2ActiveRoomStrc** ppRoom = ppRoomList; ppRoom != ppRoomEnd; ++ppRoom)
        {
            D2ActiveRoomStrc* pRoom = *ppRoom;
            if (pRoom == UNITS_GetRoom(pUnit))
            {
                D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient, 0);
                sub_0000000140479090(pClient, pPlayer, pUnit, 0);
                break;
            }
        }

        pClient = pNext;
        if (!pClient)
        {
            break;
        }

        pNext = CLIENTS_GetNext(pClient);
    }
}

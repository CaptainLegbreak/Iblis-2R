// D2R rewrite of Iblis-Codex MONSTERAI_CloseNpcInteractions (1.14d, Source/D2Game/Monster/MonsterAI.cpp): closes the
// NPC's trade or gamble window for every player interacting with it. With bAdjacent, players in the NPC's adjacent
// rooms also get packet 0x62. The 1.14d interaction list is gone; players are found through their player data
// (+0xF8 holds the interacting NPC's id).
struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc;
struct D2ActiveRoomStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF8];
    int nInteractGUID;                               // +0xF8
};

D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, unsigned int* pNumRooms);   // 0x00000001402EFDE0
// iblis: differs the caller compares the count unsigned (jbe/jb)
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
void sub_00000001404799D0(D2ClientStrc* pClient, unsigned char nHeader, bool bArg2, int nUnitGUID, bool bArg4);   // 0x00000001404799D0
D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient, int bWarn);   // 0x0000000140484C90
D2ClientStrc* CLIENTS_GetFirstClient(D2GameStrc* pGame);   // 0x0000000140484D70
D2ClientStrc* CLIENTS_GetNext(D2ClientStrc* pClient);   // 0x0000000140484FD0
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit); // 0x000000014048FF00
bool sub_0000000140490BA0(D2UnitStrc* pUnit);   // 0x0000000140490BA0
void sub_0000000140502F60(D2GameStrc* pGame, D2UnitStrc* pNpc, D2UnitStrc* pPlayer, int nArg4);   // 0x0000000140502F60

// 0x0000000140545800
void sub_0000000140545800(D2UnitStrc* pNpc, bool bAdjacent)
{
    if (bAdjacent)
    {
        D2ActiveRoomStrc** ppRoomList = nullptr;
        unsigned int nNumRooms = 0;
        DUNGEON_GetAdjacentRoomsListFromRoom(UNITS_GetRoom(pNpc), &ppRoomList, &nNumRooms);
        for (unsigned int i = 0; i < nNumRooms; ++i)
        {
            for (D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRoomList[i]); pUnit; pUnit = sub_000000014034B4A0_GetRoomNext(pUnit))
            {
                if (sub_0000000140490BA0(pUnit))
                {
                    const int nInteractGUID = UNITS_GetUnitId(pNpc, "D2Game\\src\\Monster\\MonsterAI.cpp", 438);
                    if (UNITS_GetPlayerData(pUnit)->nInteractGUID == nInteractGUID)
                    {
                        sub_0000000140502F60(SUNIT_GetGameFromUnit(pUnit), pNpc, pUnit, 0);
                        const int nNpcGUID = UNITS_GetUnitId(pNpc, "D2Game\\src\\Monster\\MonsterAI.cpp", 441);
                        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
                        sub_00000001404799D0(pClient, 0x62, true, nNpcGUID, false);
                    }
                }
            }
        }
    }

    D2ClientStrc* pClient = CLIENTS_GetFirstClient(SUNIT_GetGameFromUnit(pNpc));
    if (!pClient)
    {
        return;
    }

    for (D2ClientStrc* pNext = CLIENTS_GetNext(pClient);; pNext = CLIENTS_GetNext(pClient))
    {
        D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient, 0);
        if (pPlayer)
        {
            const int nInteractGUID = UNITS_GetUnitId(pNpc, "D2Game\\src\\Monster\\MonsterAI.cpp", 448);
            if (UNITS_GetPlayerData(pPlayer)->nInteractGUID == nInteractGUID)
            {
                sub_0000000140502F60(SUNIT_GetGameFromUnit(pPlayer), pNpc, pPlayer, 0);
            }
        }
        pClient = pNext;
        if (!pClient)
        {
            break;
        }
    }
}

// 0x00000001405E39A0  Source/D2Game/Player/PartyScreen.cpp
// Adapted from Iblis-Codex PARTYSCREEN_ToggleHostile, PARTYSCREEN_OpenHostilityWithPlayerOrParty and
// PARTYSCREEN_PlayerLeftParty (1.14d, Source/D2Game/PLAYER/PartyScreen_005A5DC0.cpp) and D2MOO (MIT): a player in
// town declares or withdraws hostility toward another. Declaring is rate-limited, goes out to the other's whole
// party, removes the declarer's town portal and takes him out of a party they shared.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void PLAYERLIST_AllocPlayerList(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x00000001405077C0
int sub_0000000140508020(D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2, int nFlag);   // 0x0000000140508020
void sub_0000000140507C30(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x0000000140507C30
long long sub_0000000140507BD0(D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x0000000140507BD0
long long sub_000000014120D720();   // 0x000000014120D720
// iblis: differs the tick count is used as a 64-bit value here (cmp rbx, rax; lea r8, [rax+60000])
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
void sub_00000001405282B0(D2UnitStrc* pPlayer, unsigned char nEvent, const char* szName);   // 0x00000001405282B0
void sub_0000000140507F30(D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2, long long nTick);   // 0x0000000140507F30
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void sub_00000001405E8CC0(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x00000001405E8CC0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_00000001405E3FA0(D2ClientStrc* pClient, int nUnitGUID, int nEvent);   // 0x00000001405E3FA0
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArg);   // 0x0000000140506ED0
void sub_0000000140424C20(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140424C20
void sub_00000001405070B0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001405070B0
void sub_00000001405E8C40(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2);   // 0x00000001405E8C40
void sub_00000001405E4070(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E4070
void sub_00000001405E3DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E3DD0

static __forceinline void PARTYSCREEN_OpenHostilityWithPlayerOrParty(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2)
{
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer2);
    if (nPartyId == 0xFFFF)
    {
        sub_00000001405E8CC0(pGame, pPlayer1, pPlayer2);
        sub_00000001405E8CC0(pGame, pPlayer2, pPlayer1);
        const int nPlayerGUID = UNITS_GetUnitId(pPlayer1, "D2Game\\src\\Player\\PartyScreen.cpp", 434);
        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer2);
        sub_00000001405E3FA0(pClient, nPlayerGUID, 3);
    }
    else if (STATLIST_GetUnitBaseStat(pPlayer1, 12, 0) >= 9)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, sub_00000001405E4070, pPlayer1);
    }
}

static __forceinline void PARTYSCREEN_PlayerLeftParty(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    PARTY_IteratePartyMembers(pGame, nPartyId, sub_00000001405E3DD0, pPlayer);
    sub_00000001405070B0(pGame, pPlayer);
}

// 0x00000001405E39A0
bool PARTYSCREEN_ToggleHostile(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2, int nParam)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer1);
    if (!pRoom || !DUNGEON_IsRoomInTown(pRoom) || STATLIST_GetUnitBaseStat(pPlayer1, 12, 0) < 9 || STATLIST_GetUnitBaseStat(pPlayer2, 12, 0) < 9)
    {
        return false;
    }

    PLAYERLIST_AllocPlayerList(pGame, pPlayer1, pPlayer2);
    PLAYERLIST_AllocPlayerList(pGame, pPlayer2, pPlayer1);
    if (sub_0000000140508020(pPlayer1, pPlayer2, 8) == nParam)
    {
        sub_0000000140507C30(pGame, pPlayer1, pPlayer2);
        sub_0000000140507C30(pGame, pPlayer2, pPlayer1);
        return false;
    }

    if (!sub_0000000140508020(pPlayer1, pPlayer2, 8) && STATLIST_UnitGetStatValue(pPlayer2, 12, 0) < 9)
    {
        return false;
    }

    if (nParam)
    {
        if (sub_0000000140507BD0(pPlayer1, pPlayer2) > sub_000000014120D720())
        {
            SUNIT_AttachSound(pPlayer1, 20, pPlayer1);
            sub_00000001405282B0(pPlayer1, 16, nullptr);
            sub_0000000140507C30(pGame, pPlayer1, pPlayer2);
            sub_0000000140507C30(pGame, pPlayer2, pPlayer1);
        }
        else
        {
            sub_0000000140507F30(pPlayer1, pPlayer2, sub_000000014120D720() + 60000);
            PARTYSCREEN_OpenHostilityWithPlayerOrParty(pGame, pPlayer1, pPlayer2);
            sub_0000000140424C20(pGame, pPlayer1);
        }

        nParam = SUNIT_GetPartyId(pPlayer1);
        if (static_cast<unsigned short>(nParam) != 0xFFFF && static_cast<unsigned short>(nParam) == SUNIT_GetPartyId(pPlayer2))
        {
            PARTYSCREEN_PlayerLeftParty(pGame, pPlayer1);
            return true;
        }
    }
    else
    {
        sub_00000001405E8C40(pGame, pPlayer1, pPlayer2);
        const int nPlayerGUID = UNITS_GetUnitId(pPlayer1, "D2Game\\src\\Player\\PartyScreen.cpp", 528);
        D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer2);
        sub_00000001405E3FA0(pClient, nPlayerGUID, 4);
    }

    return true;
}

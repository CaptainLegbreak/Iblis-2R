// PARTYSCREEN_ToggleHostile, after Iblis-Codex (Source/D2Game/PLAYER/PartyScreen_005A5DC0.cpp): a player in town turns
// hostility towards another player on or off. Both must have reached level 9.
#include "D2Assert.h"
#include <cstring>

struct D2GameStrc;
struct Game_1403C2B40;
struct StatList;
struct StatRecord;

struct D2ClientStrc
{
    int nClientId;                          // 0x00
    char unk0x04[0x14];
    unsigned long long unk0x18;             // 0x18
};

struct D2PlayerDataStrc
{
    char unk0x000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
    char unk0x0F8[0xF0];
    long long nHostileDelay;                // 0x1E8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x70];
    StatList* stats;                        // 0x088
    char unk0x090[0x22];
    unsigned short nSoundId;                // 0x0B2
    char unk0x0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char unk0x0C0[0x18];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};

struct Node_140333B90
{
    unsigned nUnitId;                       // 0x00
    unsigned int dwFlags;                      // 0x04
    void* p8;                               // 0x08, the time until which the player may not be made hostile
};

#pragma pack(push, 1)
struct D2GSPacketSrv5A
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    unsigned char nColor;                   // 0x02
    int nParam;                             // 0x03
    unsigned char nEvent;                   // 0x07
    char szText[26];                        // 0x08
};
#pragma pack(pop)

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_140313930
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Send(int nId, StringRange_140313930* pText);   // 0x28
};

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
extern char g_0000000141915830[];   // 0x0000000141915830

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403330E0
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
void sub_0000000140333350(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x0000000140333350
struct Unit_140333B90;
void sub_0000000140333750(void* pGame, Unit_140333B90* pFirst, Unit_140333B90* pSecond);   // 0x0000000140333750
void* sub_0000000140333B90(D2UnitStrc* pUnit, void* pOther);   // 0x0000000140333B90
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0
void sub_00000001403F7510(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403F7510
int sub_00000001403F7450(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403F7450
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740
void PLAYER_RemoveTownPortal(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C6DA0
void PARTY_LeaveParty(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140332860
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void PARTY_ForAllMembersDo(D2GameStrc* pGame, unsigned short nPartyId, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x0000000140332B40
void sub_00000001403BE2F0(void* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403BE2F0
struct Unit_1403BE170;
void sub_00000001403BE170(void* pGame, Unit_1403BE170* pPlayer, Unit_1403BE170* pTarget);   // 0x00000001403BE170

inline bool DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    return DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId);
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, (nStat << 16) + nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline D2ClientStrc* PLAYER_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

__forceinline int PLAYERLIST_CheckFlag(D2UnitStrc* pPlayer, D2UnitStrc* pOther, int nFlag)
{
    Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
    if (pPlayer == pOther || !pNode)
        return 0;
    return pNode->dwFlags & nFlag;
}

inline void PLAYERLIST_BroadcastFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    sub_0000000140333750(pGame, reinterpret_cast<Unit_140333B90*>(pPlayer), reinterpret_cast<Unit_140333B90*>(pOther));
}

inline void PLAYERLIST_SetHostileDelay(D2UnitStrc* pPlayer, D2UnitStrc* pOther, long long nDelay)
{
    Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
    if (pNode)
        pNode->p8 = reinterpret_cast<void*>(nDelay);
}

inline void PLAYERLIST_SetLastHostileTime(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    if (pPlayerData)
        pPlayerData->nHostileDelay = GetTickCount64();
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pSync)
{
    pUnit->nSoundId = nSoundId;
    pUnit->pSoundSync = pSync;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline void D2GAME_PACKETS_SendPacket0x5A(D2ClientStrc* pClient, const D2GSPacketSrv5A* pPacket)
{
    D2GSPacketSrv5A tPacket = *pPacket;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

inline void CLIENTS_CopyName(D2ClientStrc* pClient, char* szName)
{
    *reinterpret_cast<unsigned long long*>(szName) = pClient->unk0x18;
}

__forceinline void PLRTRADE_SendEventPacketToPlayer(D2UnitStrc* pPlayer, unsigned char nType)
{
    D2GSPacketSrv5A tPacket = {};
    tPacket.nHeader = 0x5A;
    tPacket.nType = nType;
    tPacket.nColor = 0;
    tPacket.nParam = 0;
    if (pPlayer)
        CLIENTS_CopyName(PLAYER_GetClient(pPlayer), tPacket.szText);
    D2GAME_PACKETS_SendPacket0x5A(PLAYER_GetClient(pPlayer), &tPacket);
}

inline void PARTYSCREEN_OpenHostilityWithPlayerOrParty(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2)
{
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer2);
    if (nPartyId == 0xFFFF)
    {
        sub_00000001403F7510(reinterpret_cast<Game_1403C2B40*>(pGame), pPlayer1, pPlayer2);
        sub_00000001403F7510(reinterpret_cast<Game_1403C2B40*>(pGame), pPlayer2, pPlayer1);
        sub_00000001403BD740(PLAYER_GetClient(pPlayer2), UNITS_GetUnitId(pPlayer1), 3);
    }
    else if (STATLIST_GetUnitBaseStat(pPlayer1, 12, 0) >= 9)
    {
        PARTY_ForAllMembersDo(pGame, nPartyId, reinterpret_cast<PLAYERCALLBACK>(sub_00000001403BE2F0), pPlayer1);
    }
}

// 0x00000001403BE3B0
bool sub_00000001403BE3B0(D2GameStrc* pGame, D2UnitStrc* pPlayer1, D2UnitStrc* pPlayer2, int bHostile)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer1);
    if (!pRoom || !DUNGEON_IsRoomInTown(pRoom) || STATLIST_GetUnitBaseStat(pPlayer1, 12, 0) < 9 || STATLIST_GetUnitBaseStat(pPlayer2, 12, 0) < 9)
        return false;

    // The callee never reads its game (LTCG dropped it).
    sub_0000000140333350(nullptr, pPlayer1, pPlayer2);
    sub_0000000140333350(nullptr, pPlayer2, pPlayer1);
    if (PLAYERLIST_CheckFlag(pPlayer1, pPlayer2, 8) == bHostile)
    {
        PLAYERLIST_BroadcastFlags(pGame, pPlayer1, pPlayer2);
        PLAYERLIST_BroadcastFlags(pGame, pPlayer2, pPlayer1);
        return false;
    }

    if (!PLAYERLIST_CheckFlag(pPlayer1, pPlayer2, 8) && STATLIST_UnitGetStatValue(pPlayer2, 12, 0) < 9)
        return false;

    if (bHostile)
    {
        const long long nNow = GetTickCount64();
        if (reinterpret_cast<long long>(sub_0000000140333B90(pPlayer1, pPlayer2)) > nNow)
        {
            SUNIT_AttachSound(pPlayer1, 20, pPlayer1);
            PLRTRADE_SendEventPacketToPlayer(pPlayer1, 16);
            PLAYERLIST_BroadcastFlags(pGame, pPlayer1, pPlayer2);
            PLAYERLIST_BroadcastFlags(pGame, pPlayer2, pPlayer1);
        }
        else
        {
            PLAYERLIST_SetHostileDelay(pPlayer1, pPlayer2, GetTickCount64() + 60000);
            PLAYERLIST_SetLastHostileTime(pPlayer1);
            PARTYSCREEN_OpenHostilityWithPlayerOrParty(pGame, pPlayer1, pPlayer2);
            PLAYER_RemoveTownPortal(pGame, pPlayer1);
        }
    }
    else
    {
        sub_00000001403F7450(reinterpret_cast<Game_1403C2B40*>(pGame), pPlayer1, pPlayer2);
        sub_00000001403BD740(PLAYER_GetClient(pPlayer2), UNITS_GetUnitId(pPlayer1), 4);
    }

    if (bHostile)
    {
        const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer1);
        if (nPartyId != 0xFFFF && nPartyId == SUNIT_GetPartyId(pPlayer2))
        {
            PARTY_ForAllMembersDo(pGame, SUNIT_GetPartyId(pPlayer1), reinterpret_cast<PLAYERCALLBACK>(sub_00000001403BE170), pPlayer1);
            PARTY_LeaveParty(pGame, pPlayer1);
        }
    }
    return true;
}

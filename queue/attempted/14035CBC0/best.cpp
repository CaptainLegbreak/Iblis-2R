// SCMD_SendUnitLifeAndPositionUpdate
// After Iblis-Codex's SCMD_SendUnitLifeAndPositionUpdate (1.14d 0x0053CDF0, Source/D2Game/GAME/SCmd.cpp).
#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2LifeSyncStrc
{
    int unk0x00;                            // 0x00
    int nLifePercentage;                    // 0x04
    int unk0x08;                            // 0x08
    unsigned char nUpdateCount;             // 0x0C
};

struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};

struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    char unk0x40[0x50 - 0x40];
    D2LifeSyncStrc tLifeSync;               // 0x50
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* data;                     // 0x18
};

struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char pad004[0x298];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char pad2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char pad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char pad2E8[0x228];
    unsigned int dwFlags;                   // 0x510
};

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

#pragma pack(push, 1)
struct D2GSPacketSrv7F
{
    unsigned char nHeader;                  // 0x00
    unsigned char bIsPlayer;                // 0x01
    unsigned short nLifePercentage;         // 0x02
    unsigned int nUnitGUID;                 // 0x04
    unsigned short nLevelId;                // 0x08
};
struct D2GSPacketSrv90
{
    unsigned char nHeader;                  // 0x00
    unsigned int dwGUID;                    // 0x01
    unsigned int dwPosX;                    // 0x05
    unsigned int dwPosY;                    // 0x09
};
#pragma pack(pop)

int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001402CADB0(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402CADB0
int sub_000000014035CA30(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLifePercentage, int nLevelId);   // 0x000000014035CA30
struct Target_14035EB80;
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

inline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline void D2GAME_PACKETS_SendPacket(D2ClientStrc* pClient, void* pPacket, unsigned long long nSize)
{
    sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pClient));
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket) + nSize };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline int SCMD_ShouldSendLifeUpdate(int nLifePercentage, D2LifeSyncStrc* pLifeSync)
{
    int nDiff = nLifePercentage - pLifeSync->nLifePercentage;
    if (!nDiff)
        return 0;
    if (nDiff < 0)
        nDiff = -nDiff;
    if (nDiff > 8)
    {
        pLifeSync->nUpdateCount = 0;
        pLifeSync->nLifePercentage = nLifePercentage;
        return 1;
    }
    if (++pLifeSync->nUpdateCount > 6)
    {
        pLifeSync->nUpdateCount = 0;
        pLifeSync->nLifePercentage = nLifePercentage;
        return 1;
    }
    return 0;
}

inline int SCMD_ShouldSendMinionLifeUpdate(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, int nLifePercentage)
{
    if (AIGENERAL_GetMinionOwner(pUnit) != pPlayer)
        return 0;
    D2MonsterDataStrc* pMonsterData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
    if (!pMonsterData)
        return 0;
    D2LifeSyncStrc* pLifeSync = &pMonsterData->tLifeSync;
    if (!pLifeSync || pLifeSync->nLifePercentage == nLifePercentage)
        return 0;
    return SCMD_ShouldSendLifeUpdate(nLifePercentage, pLifeSync);
}

inline int SCMD_ShouldSendUnitLifeUpdate(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nLifePercentage, int nLevelId)
{
    D2_ASSERT(pPlayer);
    switch (pUnit->dwUnitType)
    {
    case 0:
        return sub_000000014035CA30(pPlayer, pUnit, nLifePercentage, nLevelId);
    case 1:
        return SCMD_ShouldSendMinionLifeUpdate(pUnit, pPlayer, nLifePercentage);
    default:
        return 0;
    }
}

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) { return hPath->wPosX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) { return hPath->wPosY; }

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x000000014035CBC0
void SCMD_SendUnitLifeAndPositionUpdate(D2ClientStrc* pClient, D2UnitStrc* hUnit)
{
    D2_ASSERT(hUnit);

    const int nLifePercentage = sub_0000000140281450(hUnit);
    D2GSPacketSrv7F tPacket7F = {};
    tPacket7F.nHeader = 0x7F;
    if (hUnit->dwUnitType == 0)
        tPacket7F.bIsPlayer = 1;
    tPacket7F.nUnitGUID = hUnit->dwUnitId;
    tPacket7F.nLifePercentage = nLifePercentage < 0xFFFF ? nLifePercentage : 0xFFFF;
    tPacket7F.nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(hUnit));

    if (SCMD_ShouldSendUnitLifeUpdate(CLIENTS_GetPlayerFromClient(pClient), hUnit, nLifePercentage, tPacket7F.nLevelId))
        D2GAME_PACKETS_SendPacket(pClient, &tPacket7F, sizeof(tPacket7F));

    if (tPacket7F.bIsPlayer)
    {
        D2UnitStrc* pClientPlayer = CLIENTS_GetPlayerFromClient(pClient);
        if (sub_00000001402CADB0(pClientPlayer, hUnit) > 50)
        {
            D2GSPacketSrv90 tPacket90 = {};
            tPacket90.nHeader = 0x90;
            tPacket90.dwGUID = hUnit->dwUnitId;
            tPacket90.dwPosX = CLIENTS_GetUnitX(hUnit);
            tPacket90.dwPosY = CLIENTS_GetUnitY(hUnit);
            D2GAME_PACKETS_SendPacket(pClient, &tPacket90, sizeof(tPacket90));
        }
    }
}

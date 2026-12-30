#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;

struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char p000[0x90];
    D2LevelStrc* pLevel;                    // 0x090
};

struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};

struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    unsigned int mode;                      // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct D2GameStrc
{
    char p00000[0x106];
    unsigned char nItemsTxtVersion;         // 0x00106
    char p00107[0x69];
    int dwGameFrame;                        // 0x00170
};

struct D2DataTablesStrc
{
    char p0000[0x1468];
    int nLevelsTxtRecordCount;              // 0x1468
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
// iblis: differs the object under the type this unit reads it with

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* hObject;                    // 0x08
    D2UnitStrc* hPlayer;                    // 0x10
};

struct Record14029FB60
{
    char p000[0xEC];
    unsigned char nWaypoint;                // 0x0EC
};

struct D2TxtRecord_0000000140254330
{
    char p000[0x98];
    unsigned int dwFrameCnt[8];             // 0x098
};

struct D2WaypointDataStrc
{
    unsigned short nFlags;                  // 0x00
    unsigned char aData[14];                // 0x02
};

#pragma pack(push, 1)
struct D2PacketWaypoint
{
    unsigned char nHeader;                  // 0x00
    D2WaypointDataStrc tData;               // 0x01
};
struct D2PacketWaypointLevel
{
    unsigned char nHeader;                  // 0x00
    unsigned char nMode;                    // 0x01
    unsigned short nLevelId;                // 0x02
};
#pragma pack(pop)

struct StringRange_140313930;
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
extern char g_0000000141915830[];   // 0x0000000141915830

int UNITS_ChangeAnimMode(void* pUnit, int nMode);   // 0x0000000140238380
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pfCallback, int nArg5, int nArg6, int nArg7);   // 0x00000001402EC000
void D2GAME_PACKETS_SendPacket(D2ClientStrc* pClient);   // 0x00000001403147B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nClassId);   // 0x0000000140254330
D2WaypointDataStrc* sub_00000001402EFE20(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402EFE20
// iblis: differs the object under the type this unit reads it with
void sub_0000000140299380(D2WaypointDataStrc* pData, unsigned short nField);   // 0x0000000140299380
// iblis: differs the object under the type this unit reads it with

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetUnitMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline void CLIENTS_SendPacket(D2ClientStrc* pClient, const void* pPacket, int nSize)
{
    if (!pClient)
        return;
    D2GAME_PACKETS_SendPacket(pClient);
    StringRange_140313930 tData = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket) + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tData);
}

inline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int DATATBLS_GetLevelsTxtRecordCount(unsigned char nVersion)
{
    return GetTables(nVersion)->nLevelsTxtRecordCount;
}

inline int WAYPOINTS_GetWaypointNo(unsigned char nVersion, int nLevelId, unsigned short* pWaypoint)
{
    *pWaypoint = 0xFF;
    if (nLevelId < DATATBLS_GetLevelsTxtRecordCount(nVersion) && nLevelId > 0)
    {
        Record14029FB60* pRecord = sub_0000000140257E10(nVersion, nLevelId);
        if (pRecord)
        {
            *pWaypoint = pRecord->nWaypoint;
            if (*pWaypoint != 0xFF)
                return 1;
        }
    }
    return 0;
}

inline void WAYPOINTS_Validate(D2WaypointDataStrc* pData)
{
    if (pData->nFlags == 0x102)
        return;
    D2_ASSERT(pData->nFlags == 0 || pData->nFlags == 0x101);
    pData->nFlags = 0x102;
}

inline void WAYPOINTS_CopyAndValidateWaypointData(D2WaypointDataStrc* pTo, D2WaypointDataStrc* pFrom)
{
    WAYPOINTS_Validate(pFrom);
    *pTo = *pFrom;
}

inline void PACKETS_SendWaypointLevel(D2ClientStrc* pClient, int nLevelId, int nMode)
{
    D2PacketWaypointLevel tPacket;
    tPacket.nHeader = 0x64;
    tPacket.nMode = (unsigned char)nMode;
    tPacket.nLevelId = (unsigned short)nLevelId;
    CLIENTS_SendPacket(pClient, &tPacket, sizeof(tPacket));
}

inline void PACKETS_SendWaypoints(D2ClientStrc* pClient, D2WaypointDataStrc* pData)
{
    D2PacketWaypoint tPacket;
    tPacket.nHeader = 0x63;
    WAYPOINTS_CopyAndValidateWaypointData(&tPacket.tData, pData);
    CLIENTS_SendPacket(pClient, &tPacket, sizeof(tPacket));
}

// Operates a waypoint: marks it as found for the player, sends the player the waypoints and starts its animation.
// 0x0000000140395750
int sub_0000000140395750(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) > 2)
        return 0;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
    unsigned short nWaypoint;
    if (!WAYPOINTS_GetWaypointNo(pOp->pGame->nItemsTxtVersion, nLevelId, &nWaypoint) || nWaypoint >= 0x70)
        return 0;
    D2WaypointDataStrc* pWaypoints = sub_00000001402EFE20(pOp->pGame, pOp->hPlayer);
    sub_0000000140299380(pWaypoints, nWaypoint);
    PACKETS_SendWaypointLevel(SUNIT_GetClientFromPlayer(pOp->hPlayer), nLevelId, 0);
    PACKETS_SendWaypoints(SUNIT_GetClientFromPlayer(pOp->hPlayer), pWaypoints);
    if (UNITS_GetUnitMode(pOp->hObject))
        return 1;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    const unsigned int nClassId = UNITS_GetClassId(pOp->hObject);
    const unsigned char nVersion = pOp->pGame->nItemsTxtVersion;
    D2TxtRecord_0000000140254330* pObjectsTxtRecord = sub_0000000140254330(nVersion, nClassId);
    EVENT_ScheduleTimer(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + 1, nullptr, 0, 0, 0);
    return 1;
}

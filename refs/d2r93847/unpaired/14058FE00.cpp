// iblis: std:c++17
// 0x000000014058FE00  Source/D2Game/Objects/ObjMode.cpp
// Adapted from Iblis-Codex's OBJECTS_OperateFunction23_Waypoint (1.14d, Source/D2Game/Objects/ObjMode.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataFlag;                         // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    char _unk0x18[0x8];
    int nObjectIdx;                                  // +0x20
};

struct D2WaypointDataStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0x58];
    D2WaypointDataStrc* pWaypointData[3];            // +0x58
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];                               // +0x98
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pTarget, int nEvent, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int WAYPOINTS_GetWaypointNoFromLevelId(unsigned char nDataFlag, int nLevelId, unsigned short* pWaypointNo);   // 0x00000001403D6670
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void WAYPOINTS_ActivateWaypoint(D2WaypointDataStrc* pData, unsigned short wField);   // 0x00000001403D6890
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140481030(D2ClientStrc* pClient, int nLevelId, int nArg);   // 0x0000000140481030
void sub_00000001404812C0(D2ClientStrc* pClient, D2WaypointDataStrc* pWaypointData);   // 0x00000001404812C0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860

// 0x000000014058FE00
int OBJECTS_OperateFunction23_Waypoint(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) > 2)
    {
        return 0;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
    unsigned short nWpNo;
    unsigned short* const tArg2 = &nWpNo;
    if (!WAYPOINTS_GetWaypointNoFromLevelId(pOp->pGame->nDataFlag, nLevelId, tArg2) || nWpNo >= 0x70)
    {
        return 0;
    }

    D2GameStrc* pGame = pOp->pGame;
    D2WaypointDataStrc* pWaypointData = UNITS_GetPlayerData(pOp->hPlayer)->pWaypointData[pGame->nDifficulty];
    WAYPOINTS_ActivateWaypoint(pWaypointData, nWpNo);
    sub_0000000140481030(SUNIT_GetClientFromPlayer(pOp->hPlayer), nLevelId, 0);
    sub_00000001404812C0(SUNIT_GetClientFromPlayer(pOp->hPlayer), pWaypointData);

    if (!(UNITS_GetUnitMode(pOp->hObject) == 0))
        return 1;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
#line 3100 "D2Game\\src\\Objects\\ObjMode.cpp"
    const int nObjectId = UNITS_GetUnitClassId(pOp->hObject, __FILE__, __LINE__);
    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataFlag, nObjectId);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + 1 + (pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
    
    return 1;
}

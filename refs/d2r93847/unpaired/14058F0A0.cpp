// Based on Iblis-Codex's OBJECTS_OperateFunction46_HellGatePortal (1.14d 0x00584750, Source/D2Game/OBJECTS/ObjMode.cpp).
// D2R checks the portal's mode first, changes act only from the Durance of Hate level 3, range-checks the
// waypoint number before activating it, and returns 1 once it warps the player.
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2UnitStrc;
struct D2WaypointDataStrc;

struct D2GameStrc
{
    unsigned char unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    unsigned char unk0x105;
    unsigned char nDataFlag;                         // +0x106
};

struct D2PlayerDataStrc
{
    unsigned char unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
    D2WaypointDataStrc* pWaypointData[3];            // +0x58
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void QUESTS_HellPortalActChange(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nLevelId, D2UnitStrc* pObject);   // 0x0000000140515050
int WAYPOINTS_GetWaypointNoFromLevelId(unsigned char nDataFlag, int nLevelId, unsigned short* pWaypointNo);   // 0x00000001403D6670
void WAYPOINTS_ActivateWaypoint(D2WaypointDataStrc* pData, unsigned short wField);   // 0x00000001403D6890
void LEVEL_WarpUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevelId, int nTileCalc);   // 0x0000000140488180

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

inline D2WaypointDataStrc* PLAYER_GetWaypointFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pWaypointData[pGame->nDifficulty];
}

// 0x000000014058F0A0
int OBJECTS_OperateFunction46_HellGatePortal(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    if (!QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 22, 13)
        && !QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 22, 0))
    {
        return 0;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
    if (nLevelId != 102)
    {
        return 0;
    }

    QUESTS_HellPortalActChange(pOp->pGame, pOp->hPlayer, nLevelId, pOp->hObject);

    unsigned short nWpNo;
    if (WAYPOINTS_GetWaypointNoFromLevelId(pOp->pGame->nDataFlag, 103, &nWpNo))
    {
        // non-original?: the original holds the number in a register across the player-data call.
        const unsigned short nWaypoint = nWpNo;
        if (nWaypoint < 112)
        {
            WAYPOINTS_ActivateWaypoint(PLAYER_GetWaypointFlags(pOp->pGame, pOp->hPlayer), nWaypoint);
        }
    }

    LEVEL_WarpUnit(pOp->pGame, pOp->hPlayer, 103, 0);
    return 1;
}

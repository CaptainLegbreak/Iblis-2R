// Iblis-Codex's CLIENTS_ChangeRoom (1.14d 0x00537B50, Source/D2Game/GAME/Clients.cpp), D2R form: logs a client that
// loses its room without changing acts, and updates two D2R flags after the move.
#include "D2Assert.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct D2SkillListStrc
{
    char unk0x00[0x08];
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2PlayerDataStrc
{
    char unk0x00[0x78];
    unsigned int dwPortalFlags;             // 0x78
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08];
    unsigned int dwAnimMode;                // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x40[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x10];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x20];
    int nNumRooms;                          // 0x40
};

struct LevelState_140332B90
{
    char unk0x000[0x2F0];
    bool bFlag;                             // 0x2F0
};
struct LevelEntry_140332B90
{
    int nLevelId;                           // 0x00
    char unk0x04[0x0C];
};
struct D2GameStrc
{
    char unk0x0000[0x1D0];
    LevelState_140332B90* pLevelStates[0x88];   // 0x1D0
    char unk0x0610[0x5820 - 0x610];
    LevelEntry_140332B90* pEntries;         // 0x5820
    unsigned long long nEntries;            // 0x5828
};

struct D2ClientStrc
{
    char unk0x00[0x04];
    int nClientState;                       // 0x04
    char unk0x08[0x294];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    unsigned char nActNo;                   // 0x2E8
    int nPlayerSyncCount;                   // 0x2EC
    D2ActiveRoomStrc* pRoom;                // 0x2F0
    char unk0x2F8[0x218];
    unsigned char nFlags_510;               // 0x510
    char unk0x511[0x9A8 - 0x511];
    int n9A8;                               // 0x9A8
};

struct D2DataTables
{
    char unk0x0000[0x18E0];
    int* pPortalLevels;                     // 0x18E0
    int nPortalLevels;                      // 0x18E8
};
struct D2DataTablesSlotStrc
{
    D2DataTables* tables;
    void* other;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140331F70(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc* pOldRoom);   // 0x0000000140331F70
void sub_0000000140337450(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x0000000140337450
void sub_0000000140337710(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x0000000140337710
void sub_0000000140384B80(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient, int nUnused);   // 0x0000000140384B80

inline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->nFlags_510 & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms)
{
    if (pRoom)
    {
        *pppRoomList = pRoom->ppRoomList;
        *pNumRooms = pRoom->nNumRooms;
    }
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int SKILLS_GetSkillIdFromSkill(D2SkillStrc* pSkill)
{
    if (pSkill)
        return pSkill->pSkillsTxt->nSkillId;
    return -1;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].tables;
}

inline unsigned int DATATBLS_GetPortalFlag(unsigned char nVersion, int nLevelId)
{
    D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
    for (int i = 0; i < pTables->nPortalLevels; ++i)
    {
        if (pTables->pPortalLevels[i] == nLevelId)
            return 1 << i;
    }
    return 0;
}

inline bool GAME_HasLevelEntry(D2GameStrc* pGame, int nLevelId)
{
    for (LevelEntry_140332B90* pEntry = pGame->pEntries; pEntry != pGame->pEntries + pGame->nEntries; ++pEntry)
    {
        if (pEntry->nLevelId == nLevelId)
            return true;
    }
    return false;
}

// 0x0000000140332B90
void sub_0000000140332B90(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom)
{
    if (!pClient || !pClient->pGame)
    {
        return;
    }

    D2ActiveRoomStrc* pClientRoom = pClient->pRoom;
    if (!pRoom && pClient->nClientState != 5)
    {
        D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient);
        const int bOldRoomValid = pClientRoom != nullptr;
        const int nOldLevelId = DUNGEON_GetLevelIdFromRoom(pClientRoom);
        int nX = -1;
        int nY = -1;
        unsigned int nMode = 0;
        int nLeftSkill = -1;
        int nRightSkill = -1;
        if (pPlayer)
        {
            nX = UNITS_GetXPosition(pPlayer);
            nY = UNITS_GetYPosition(pPlayer);
            nMode = pPlayer->dwAnimMode;
            D2SkillListStrc* pSkills = pPlayer->pSkills;
            if (pSkills)
            {
                nLeftSkill = SKILLS_GetSkillIdFromSkill(pSkills->pLeftSkill);
                nRightSkill = SKILLS_GetSkillIdFromSkill(pSkills->pRightSkill);
            }
        }
        sub_0000000140BD1C10("ClientChangeRoom", 4, "<>", 0, "sClientChangeRooms: new room is null and we are not moving between acts. oldRoomValid=%d oldLevelId=%d unitGamePos=(%d,%d) unitMode=%u leftSkill=%d rightSkill=%d clientState=%d",
            bOldRoomValid, nOldLevelId, nX, nY, nMode, nLeftSkill, nRightSkill, pClient->nClientState);
    }

    if (pClientRoom == pRoom)
    {
        return;
    }

    sub_0000000140331F70(pClient, pRoom, pClientRoom);

    D2ActiveRoomStrc** ppAdjacentRooms = nullptr;
    int nAdjacentRooms = 0;
    DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppAdjacentRooms, &nAdjacentRooms);

    D2ActiveRoomStrc** ppClientAdjacentRooms = nullptr;
    int nClientAdjacentRooms = 0;
    DUNGEON_GetAdjacentRoomsListFromRoom(pClientRoom, &ppClientAdjacentRooms, &nClientAdjacentRooms);

    for (int i = 0; i < nAdjacentRooms; ++i)
    {
        int j = 0;
        while (j < nClientAdjacentRooms)
        {
            if (ppAdjacentRooms[i] == ppClientAdjacentRooms[j])
            {
                break;
            }
            ++j;
        }
        if (j >= nClientAdjacentRooms)
        {
            sub_0000000140337450(pClient->pGame, ppAdjacentRooms[i], pClient);
        }
    }

    for (int i = 0; i < nClientAdjacentRooms; ++i)
    {
        int j = 0;
        while (j < nAdjacentRooms)
        {
            if (ppClientAdjacentRooms[i] == ppAdjacentRooms[j])
            {
                break;
            }
            ++j;
        }
        if (j >= nAdjacentRooms)
        {
            sub_0000000140337710(pClient->pGame, ppClientAdjacentRooms[i], pClient);
            if (pClient->pRoom == ppClientAdjacentRooms[i])
            {
                sub_0000000140384B80(pClient->pGame, CLIENTS_GetPlayerFromClient(pClient), pClient, 0);
            }
        }
    }

    pClient->pRoom = pRoom;

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    D2GameStrc* pGame = pClient->pGame;
    LevelState_140332B90* pLevelState = pGame->pLevelStates[nLevelId];
    if (pLevelState)
    {
        const bool bHasEntry = GAME_HasLevelEntry(pGame, nLevelId);
        if (pLevelState->bFlag == bHasEntry && bHasEntry)
        {
            pClient->n9A8 = 1;
        }
    }

    if (pRoom && pClient->pPlayer)
    {
        D2UnitStrc* pPlayer = pClient->pPlayer;
        const int nNewLevelId = pRoom->data->pLevel->nLevelId;
        UNITS_GetPlayerData(pPlayer)->dwPortalFlags |= DATATBLS_GetPortalFlag(pPlayer->nVersion, nNewLevelId);
    }
}

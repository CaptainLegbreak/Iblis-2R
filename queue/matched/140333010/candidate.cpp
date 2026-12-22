// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2QuestArgStrc;
struct D2UnitStrc
{
    char unk0x00[0x128];
    unsigned int secondaryFlags;                 // 0x128
    char unk0x12C[0x24];
    D2UnitStrc* nextUpdate;                  // 0x150
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x10];
    D2DrlgRoomStrc* data;              // 0x18
    char unk0x20[0x10];
    D2UnitStrc* updateHead;                 // 0x30
    char unk0x38[0x8];
    unsigned int nNumRooms;                    // 0x40
};
struct D2QuestDataStrc
{
    char unk0x00[0x270];
    void (*pfCallback[15])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x270
    char unk0x2E8[0x28];
    D2QuestDataStrc* next;                 // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;           // 0x00
};
struct D2ActStrc
{
    int nInitialized;                       // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x190];
    D2ActStrc** actII;                      // 0x190
    char unk0x198[0x2040];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2ClientStrc
{
    char unk0x00[0x29C];
    int nUnitType;                        // 0x29C
    int nUnitId;                        // 0x2A0
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    unsigned char nActNo;                   // 0x2E8
    int nPlayerSyncCount;                   // 0x2EC
    D2ActiveRoomStrc* pRoom;                // 0x2F0
    char unk0x2F8[0x218];
    unsigned char nFlags_510;                   // 0x510
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    int nEventType;                              // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* unk0x20;
    int nOldLevel;                          // 0x28
    int unk0x2C;
    int nNewLevel;                          // 0x30
    int unk0x34;
    void* unk0x38;
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_0000000140337270(D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient);   // 0x0000000140337270
void sub_00000001403370C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x00000001403370C0
void sub_0000000140254FB0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140254FB0
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void sub_00000001403750F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nOldLevel, int nNewLevel);   // 0x00000001403750F0
void sub_0000000140332B90(D2ClientStrc* pClient, D2ActiveRoomStrc* pRoom);   // 0x0000000140332B90
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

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

inline void LEVEL_SynchronizeUnits(D2GameStrc* pGame, D2ActiveRoomStrc* pClientRoom, D2ClientStrc* pClient)
{
    D2_ASSERT(pGame->actII[pClient->nActNo]);
    if (pGame->actII[pClient->nActNo]->nInitialized == 0)
        return;
    const unsigned int nNumRooms = pClientRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pClientRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2ActiveRoomStrc* pRoom = ppRoomList[i];
        D2_ASSERT(pRoom);
        D2UnitStrc* next;
        for (D2UnitStrc* pUnit = pRoom->updateHead; pUnit; pUnit = next)
        {
            next = pUnit->nextUpdate;
            sub_00000001403370C0(pGame, pUnit, pClient);
        }
    }
}

inline void QUESTS_EventCallback(D2QuestArgStrc* pQuestArg)
{
    D2GameStrc* pGame = pQuestArg->pGame;
    if (!pGame->pQuestControl)
        return;
    D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest;
    if (!pQuest)
        return;
    D2QuestDataStrc* next;
    do
    {
        if (pQuest->pfCallback[pQuestArg->nEventType])
            pQuest->pfCallback[pQuestArg->nEventType](pQuest, pQuestArg);
        next = pQuest->next;
        pQuest = next;
    } while (next);
}

inline void QUESTS_ChangeLevel(D2GameStrc* pGame, int nOldLevel, int nNewLevel, D2UnitStrc* pPlayer)
{
    D2QuestArgStrc tQuestArg;
    tQuestArg.pGame = pGame;
    tQuestArg.nEventType = 3;
    tQuestArg.nOldLevel = nOldLevel;
    tQuestArg.nNewLevel = nNewLevel;
    tQuestArg.pPlayer = pPlayer;
    QUESTS_EventCallback(&tQuestArg);
}

// Brings a client up to date with its player's room: its units, the player's stats and items, and a change of level.
// 0x0000000140333010
void CLIENTS_SynchronizePlayer(D2GameStrc* pGame, D2ClientStrc* pClient)
{
    if (!pGame || !pClient)
        return;
    D2ActiveRoomStrc* pClientRoom = pClient->pRoom;
    D2UnitStrc* pPlayer = CLIENTS_GetPlayerFromClient(pClient);
    if (!pPlayer || !pClientRoom)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    sub_0000000140337270(pClientRoom, pClient);
    LEVEL_SynchronizeUnits(pGame, pClientRoom, pClient);
    sub_0000000140254FB0(pPlayer, pPlayer);
    if (pPlayer->secondaryFlags & 0x200000)
        sub_000000014031BC80(pGame, pPlayer, 1);
    ++pClient->nPlayerSyncCount;
    if (pClientRoom != pRoom)
    {
        const int nOldLevel = DUNGEON_GetLevelIdFromRoom(pClientRoom);
        const int nNewLevel = DUNGEON_GetLevelIdFromRoom(pRoom);
        if (nOldLevel != nNewLevel)
        {
            QUESTS_ChangeLevel(pGame, nOldLevel, nNewLevel, pPlayer);
            sub_00000001403750F0(pGame, pPlayer, nOldLevel, nNewLevel);
        }
        sub_0000000140332B90(pClient, pRoom);
    }
    if (UNITS_GetRoom(pPlayer))
        sub_00000001402AA2B0(pPlayer);
}

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc
{
    unsigned char* pBits;                   // 0x00
};
struct D2QuestDataStrc;
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirstQuest;           // 0x00
    int unk0x08;                            // 0x08
    int bReady;                             // 0x0C
    D2BitBufferStrc* pGlobalFlags;          // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
    char unk0x174[0x2064];
    D2QuestInfoStrc* pQuestInfo;            // 0x21D8
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char unk0x18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    char unk0x10[0x1];
    bool bNotIntro;                         // 0x011
    char unk0x12[0x2];
    unsigned char fState;                   // 0x014
    char unk0x15[0x1C];
    bool bJerhynPalaceInitialized;          // 0x031
    char unk0x32[0x22];
    D2CoordStrc tGuardCoords;               // 0x054
    char unk0x5C[0x2B4];
    D2QuestDataStrc* pNext;                 // 0x310
};
struct SpawnArgs_140430680
{
    void* game;                             // 0x00
    D2ActiveRoomStrc* room;                 // 0x08
    void* p10;                              // 0x10
    int id;                                 // 0x18
    int enabled;                            // 0x1C
    int zero;                               // 0x20
    int x;                                  // 0x24
    int y;                                  // 0x28
    int n2C;                                // 0x2C
    unsigned short flags;                   // 0x30
    unsigned short unknown;                 // 0x32
    unsigned int unknown2;                  // 0x34
    void* extra = nullptr;                  // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_000000014040DE20(D2QuestDataStrc* pQuestData, D2UnitStrc* pObject, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord);   // 0x000000014040DE20
int sub_00000001402CA820(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x00000001402CA820

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestInfo = pGame->pQuestInfo;
    D2_ASSERT(pQuestInfo->bReady);
    return sub_00000001402CA820(pQuestInfo->pGlobalFlags, nQuest, nState);
}

inline void* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 tArgs;
    tArgs.zero = 0;
    tArgs.id = nId;
    tArgs.enabled = nMode;
    tArgs.room = pRoom;
    tArgs.game = pGame;
    tArgs.n2C = n2C;
    tArgs.p10 = nullptr;
    tArgs.flags = nFlags;
    tArgs.x = nX;
    tArgs.y = nY;
    return Spawn(&tArgs);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (pGame->pQuestInfo)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestInfo->pFirstQuest; pQuest; pQuest = pQuest->pNext)
        {
            if (pQuest->id == nQuest)
                return pQuest;
        }
    }
    return nullptr;
}

inline bool ACT2Q4_IsJerhynInPalace(D2QuestDataStrc* pQuestData)
{
    if (QUESTS_GetGlobalState(pQuestData->pGame, 8, 13) || QUESTS_GetGlobalState(pQuestData->pGame, 9, 13))
        return true;
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 13);
    return !pQuest || !pQuest->bNotIntro || pQuest->fState >= 2;
}

// The palace door object: puts the guard before it until the quest is done, and Jerhyn where he belongs.
// 0x000000014040EA90
void ACT2Q4_InitializeJerhynPalaceObject(D2QuestDataStrc* pQuestData, D2ObjInitFnStrc* pOp)
{
    if (QUESTS_GetGlobalState(pQuestData->pGame, 14, 13) != 1)
    {
        D2ActiveRoomStrc* pRoom = pOp->pRoom;
        const int nX = pOp->nX + 1;
        pQuestData->tGuardCoords.nX = nX;
        pQuestData->tGuardCoords.nY = pOp->nY;
        D2GAME_SpawnMonster(pQuestData->pGame, pRoom, nX, pQuestData->tGuardCoords.nY, 331, 1, -1, 0);
    }
    Event(pOp->pGame, pOp->pObject, 7, pOp->pGame->frame + 1, nullptr, 0, 0, 0);
    D2CoordStrc tCoord;
    tCoord.nX = pOp->nX;
    tCoord.nY = pOp->nY;
    if (!pQuestData->bJerhynPalaceInitialized && ACT2Q4_IsJerhynInPalace(pQuestData))
        sub_000000014040DE20(pQuestData, pOp->pObject, pOp->pRoom, &tCoord);
}

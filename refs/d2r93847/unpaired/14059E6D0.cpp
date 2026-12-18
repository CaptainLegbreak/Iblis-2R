// 0x000000014059E6D0  Source/D2Game/Quests/a2q4.cpp
// Adapted from Iblis-Codex's ACT2Q4_InitializeJerhynPalaceObject (1.14d, Source/D2Game/Quests/a2q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x10];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x11];
    unsigned char bJerhynPalaceInitialized;          // +0x11
    char _unk0x12[0x22];
    D2CoordStrc pGuardCoords;                        // +0x34
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0xB];
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2UnitStrc* MONSTERSPAWN_SpawnAtCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, short nFlags);   // 0x0000000140492AA0
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void ACT2Q4_InitializeJerhynMonster(D2QuestDataStrc* pQuestData, D2UnitStrc* pObject, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords);   // 0x00000001405A1370
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x000000014059E6D0
void ACT2Q4_InitializeJerhynPalaceObject(D2QuestDataStrc* pQuestData, D2ObjInitFnStrc* pOp)
{
    D2Act2Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (QUESTS_GetGlobalState(pQuestData->pGame, 14, 13) != 1)
    {
        D2ActiveRoomStrc* pRoom = pOp->pRoom;
        pQuestDataEx->pGuardCoords.nX = pOp->nX + 1;
        pQuestDataEx->pGuardCoords.nY = pOp->nY;
        MONSTERSPAWN_SpawnAtCoordinates(pQuestData->pGame, pRoom, pQuestDataEx->pGuardCoords.nX, pQuestDataEx->pGuardCoords.nY, 331, 1, 0);
    }

    EVENT_SetEvent(pOp->pGame, pOp->pObject, 7, pOp->pGame->dwGameFrame + 1, 0, 0, 0);

    D2CoordStrc tCoords;
    tCoords.nX = pOp->nX;
    tCoords.nY = pOp->nY;
    if (pQuestDataEx->bJerhynPalaceInitialized)
    {
        return;
    }

    if (!QUESTS_GetGlobalState(pQuestData->pGame, 8, 13) && !QUESTS_GetGlobalState(pQuestData->pGame, 9, 13))
    {
        D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 13);
        if (pQuest && pQuest->bNotIntro && pQuest->fState < 2)
        {
            return;
        }
    }

    ACT2Q4_InitializeJerhynMonster(pQuestData, pOp->pObject, pOp->pRoom, &tCoords);
}

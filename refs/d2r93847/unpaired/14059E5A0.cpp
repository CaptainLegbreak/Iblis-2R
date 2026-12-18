// 0x000000014059E5A0  Source/D2Game/Quests/a2q4.cpp
// Adapted from Iblis-Codex's ACT2Q4_InitializeJerhynStartObject (1.14d, Source/D2Game/Quests/a2q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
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
    char _unk0x00[0x10];
    unsigned char bJerhynStartInitialized;           // +0x10
    unsigned char bJerhynPalaceInitialized;          // +0x11
    char _unk0x12[0x2E];
    int nJerhynGUID;                                 // +0x40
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
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x000000014059E5A0
void ACT2Q4_InitializeJerhynStartObject(D2QuestDataStrc* pQuestData, D2ObjInitFnStrc* pOp)
{
    D2Act2Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->bJerhynPalaceInitialized || QUESTS_GetGlobalState(pQuestData->pGame, 8, 13) || QUESTS_GetGlobalState(pQuestData->pGame, 12, 13))
    {
        return;
    }

    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 13);
    if (!pQuest || !pQuest->bNotIntro || pQuest->fState >= 2)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom = pOp->pRoom;
    D2CoordStrc pCoord;
    pCoord.nX = pOp->nX;
    pCoord.nY = pOp->nY;

    QUESTS_GetFreePosition(pQuestData->pGame, pRoom, &pCoord, 2, 0x100, &pRoom, 10, 100);

    D2UnitStrc* pJerhyn = SpawnMonster(pQuestData->pGame, pRoom, pCoord.nX, pCoord.nY, 201, 1, -1, 0);
    if (pJerhyn)
    {
        pQuestDataEx->bJerhynStartInitialized = 1;
#line 932 "D2Game\\src\\Quests\\a2q4.cpp"
        pQuestDataEx->nJerhynGUID = UNITS_GetUnitId(pJerhyn, __FILE__, __LINE__);
    }
}

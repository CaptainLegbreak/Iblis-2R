// 0x0000000140548A40  Source/D2Game/Quests/a5q1.cpp
// Adapted from Iblis-Codex's OBJECTS_InitFunction71_LarzukStandard (1.14d, Source/D2Game/Quests/a5q1.cpp).

#include "D2Assert.h"

struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2UnitStrc
{
    char _unk0x00[0x124];
    unsigned int dwFlags0124;                        // +0x124
};

struct D2MapAIStrc
{
    int nPathNodes;                                  // +0x00
    char _unk0x04[0x4];
    void* pPosition;                                 // +0x08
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

struct D2Act5Quest1Strc
{
    D2MapAIStrc* pLarzukMapAI;                       // +0x00
    char _unk0x08[0x10];
    int nLarzukGUID;                                 // +0x18
    char _unk0x1C[0x1];
    unsigned char bLarzukSpawned;                    // +0x1D
    char _unk0x1E[0x1];
    unsigned char bLarzukMapAIChanged;               // +0x1F
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act5Quest1Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc* pUnit);   // 0x00000001404A5AF0
D2MapAIStrc* DRLGPRESET_ChangeMapAI(D2MapAIStrc** ppMapAI1, D2MapAIStrc** ppMapAI2);   // 0x00000001403DBB40

// 0x0000000140548A40
void OBJECTS_InitFunction71_LarzukStandard(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 31);
    if (!pQuestData)
    {
        return;
    }

    D2Act5Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->bLarzukSpawned)
    {
        return;
    }

    D2ActiveRoomStrc* pRoom;
    D2CoordStrc pCoord;
    pCoord.nX = pOp->nX;
    pCoord.nY = pOp->nY;
    QUESTS_GetFreePosition(pOp->pGame, pOp->pRoom, &pCoord, 2, 0x100, &pRoom, 16, 100);
    if (!pRoom)
    {
        return;
    }

    D2UnitStrc* pLarzuk = SpawnMonster(pOp->pGame, pRoom, pCoord.nX, pCoord.nY, 511, 1, 5, 0);
    if (!pLarzuk)
    {
        return;
    }

    pQuestDataEx->bLarzukSpawned = 1;
#line 756 "D2Game\\src\\Quests\\a5q1.cpp"
    pQuestDataEx->nLarzukGUID = UNITS_GetUnitId(pLarzuk, __FILE__, __LINE__);
    pLarzuk->dwFlags0124 |= 0x3000000;

    if (pQuestDataEx->pLarzukMapAI && pQuestDataEx->pLarzukMapAI->pPosition && !pQuestDataEx->bLarzukMapAIChanged)
    {
        DRLGPRESET_ChangeMapAI(&pQuestDataEx->pLarzukMapAI, AIGENERAL_GetMapAiFromUnit(pLarzuk));
        pQuestDataEx->bLarzukMapAIChanged = 1;
    }
}

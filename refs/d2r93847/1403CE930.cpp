// 0x00000001405DAB80  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction12_InifussTree (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO
// (MIT): the Tree of Inifuss drops the bark scroll for a player who has neither scroll and starts the quest.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2ActiveRoomStrc;
struct D2ItemDropStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x30];
    int nInifussTreeGUID;                            // +0x30
    char _unk0x34[0x4];
    int nBarkScrollGUID;                             // +0x38
    char _unk0x3C[0xB];
    unsigned char bInifussTreeInitialized;           // +0x47
    char _unk0x48[0x3];
    unsigned char bBarkScrollDropped;                // +0x4B
    char _unk0x4C[0xC];
    int nInifussTreeObjectMode;                      // +0x58
    char _unk0x5C[0x24];
    unsigned char bScrollAcquired;                   // +0x80
    char _unk0x81[0x3];
    int nScrollsInGame;                              // +0x84
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2QuestArgStrc;
typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0xA8[0x1C8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x20];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* ptGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemLevel, int bUnk);   // 0x000000014043FBF0
void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void sub_00000001405E0210(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001405E0210
int ACT1Q4_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2D40

static __forceinline void ACT1Q4_DebugStartedQuest(D2QuestDataStrc* pQuestData)
{
#line 491 "D2Game\\src\\Quests\\a1q4.cpp"
    QUESTS_DebugOutput(pQuestData->pGame, "Started quest", __FILE__, __LINE__);
}

// 0x00000001405DAB80
int OBJECTS_OperateFunction12_InifussTree(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 4);
    if (!pQuestData->bNotIntro || pQuestData->fState >= 6)
    {
        return 0;
    }

    D2UnitStrc* pPlayer = pOp->hPlayer;
    D2GameStrc* pGame = pOp->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 4, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 4, 1))
    {
        return 0;
    }

    if (ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' dkb') || ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' skb'))
    {
        SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }

    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    UNITS_SetDropItemCode(pOp->hObject, ' skb');
    D2UnitStrc* pItem;
    {
        int nItemLevel;
        pItem = D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 2, &nItemLevel, nullptr, -1, 0);
    }

    if (!pItem)
    {
        return 0;
    }

    SUNIT_AttachSound(pOp->hPlayer, 52, nullptr);
    ACT1Q4_DebugStartedQuest(pQuestData);
    QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a1q4.cpp", 1664);
    pQuestData->pfCallback[9] = sub_00000001405E0210;
    pQuestData->nStatusFlags = 0;
    QUESTS_UnitIterate(pQuestData, 2, pOp->hPlayer, ACT1Q4_UnitIterate_StatusCyclerEx, true);
    pQuestDataEx->bBarkScrollDropped = 1;
    pQuestDataEx->nBarkScrollGUID = UNITS_GetUnitId(pItem, "D2Game\\src\\Quests\\a1q4.cpp", 1669);
    pQuestDataEx->nInifussTreeObjectMode = 1;
    pQuestDataEx->bScrollAcquired = 1;
    ++pQuestDataEx->nScrollsInGame;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    pQuestDataEx->bInifussTreeInitialized = 1;
    pQuestDataEx->nInifussTreeGUID = UNITS_GetUnitId(pOp->hObject, "D2Game\\src\\Quests\\a1q4.cpp", 1675);
#line 1677 "D2Game\\src\\Quests\\a1q4.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}

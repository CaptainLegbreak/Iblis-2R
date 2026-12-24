// iblis: std:c++17
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2MonRegDataStrc
{
    int unk0x00;
    int nRoomsVisited;                      // 0x04
    char unk0x08[0x2C4];
    int nMonstersSpawned;                   // 0x2CC
    int nMonstersKilled;                    // 0x2D0
};
struct D2DrlgActStrc;
struct D2QuestControlStrc
{
    char unk0x00[0x0C];
    int bInitialized;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
    char unk0x18[0x14];
    bool nState;                        // 0x2C
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x89];
    D2DrlgActStrc** actII;                   // 0x190
    char unk0x198[0x38];
    D2MonRegDataStrc* pMonReg[1017];        // 0x1D0
    char unk0x2198[0x40];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct PlayerList
{
    int playerIds[32];                   // 0x00
    unsigned short playerCount;        // 0x80
};
struct D2Act1Quest1Strc
{
    PlayerList tPlayerGUIDs;           // 0x00
    unsigned char bFinished;                // 0x84
    char unk0x85[0x02];
    unsigned char bTimerActive;             // 0x87
    int nMonstersLeft;                      // 0x88
};
struct D2QuestDataStrc
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x01];
    unsigned char bNotIntro;                // 0x11
    unsigned char bActive;                  // 0x12
    unsigned char nState;               // 0x13
    unsigned char fState;                   // 0x14
    char unk0x15[0x07];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x03];
    D2Act1Quest1Strc tQuestDataEx;          // 0x20
    char unk0xAC[0x1C4];
    void (*pfCallback[15])(D2QuestDataStrc*, D2QuestArgStrc*);   // 0x270
    void* unk0x2E8;
    int nQuest;                       // 0x2F0
};
typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

extern int g_dwBitMasks[];   // 0x0000000141578EC0

unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
int sub_00000001401F80B0(unsigned char nItemsTxtVersion, D2DrlgActStrc* actII, int nLevelId);   // 0x00000001401F80B0
// iblis: differs the same object under the type this unit uses
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}

// iblis: differs the same object under the type this unit uses
void sub_000000014031FF00(D2GameStrc* pGame, PlayerList* pList, int nQuest);   // 0x000000014031FF00
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs the same object under the type this unit uses
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, bool (*pfnCallback)(D2GameStrc*, D2QuestDataStrc*), int nTicks);   // 0x000000014031B570
int sub_00000001403C8820(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403C8820
// iblis: differs the same object under the type this unit uses
int sub_00000001403C8640(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403C8640
int sub_00000001403C86E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403C86E0
// iblis: differs the same object under the type this unit uses
int sub_0000000140320170(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140320170
// iblis: differs the same object under the type this unit uses
int sub_00000001403C7FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403C7FF0
// iblis: differs the same object under the type this unit uses
bool sub_00000001403C88B0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001403C88B0
// iblis: differs the same object under the type this unit uses

__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= ((const unsigned int*)g_dwBitMasks)[nBit & 7];
}

inline bool QUESTS_IsPlayerInList(const PlayerList* pQuestGUID, int nPlayerGUID)
{
    for (int i = 0; i < pQuestGUID->playerCount; ++i)
    {
        if (pQuestGUID->playerIds[i] == nPlayerGUID)
            return true;
    }
    return false;
}

inline void QUESTS_AddPlayerGUID(PlayerList* pQuestGUID, int nPlayerGUID)
{
    if (pQuestGUID->playerCount >= 32)
        return;
    for (int i = 0; i < pQuestGUID->playerCount; ++i)
    {
        if (pQuestGUID->playerIds[i] == nPlayerGUID)
            return;
    }
    pQuestGUID->playerIds[pQuestGUID->playerCount++] = nPlayerGUID;
}

inline D2BitBufferStrc* QUESTS_GetGlobalState(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl->bInitialized);
    return pGame->pQuestControl->pQuestFlags;
}

inline D2DrlgActStrc* DUNGEON_GetAct(D2GameStrc* pGame, int nLevelId)
{
    const unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId);
    return pGame->actII[nAct];
}

// A monster of the Den of Evil dies: counts what is left, shows it from five down, and finishes the quest with the last one.
// 0x00000001403C8900
void ACT1Q1_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
        return;
    D2Act1Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    D2MonRegDataStrc* pMonReg = pQuestArg->pGame->pMonReg[8];
    D2_ASSERT(pMonReg);
    pQuestDataEx->nMonstersLeft = pMonReg->nMonstersSpawned - pMonReg->nMonstersKilled;
    if (pQuestArg->pPlayer)
    {
        const int nPlayerGUID = pQuestArg->pPlayer->id;
        if (!QUESTS_IsPlayerInList(&pQuestDataEx->tPlayerGUIDs, nPlayerGUID))
            QUESTS_AddPlayerGUID(&pQuestDataEx->tPlayerGUIDs, nPlayerGUID);
    }
    D2DrlgActStrc* actII = DUNGEON_GetAct(pQuestArg->pGame, 8);
    const unsigned char nVersion = pQuestArg->pGame->nItemsTxtVersion;
    if (sub_00000001401F80B0(nVersion, actII, 8) <= pMonReg->nRoomsVisited)
    {
        if (pMonReg->nMonstersKilled == pMonReg->nMonstersSpawned)
        {
            
                QUESTS_StateDebug(pQuestData->pGame, "Finished quest");
            pQuestDataEx->bFinished = 1;
            pQuestData->pfCallback[2] = nullptr;
            QUESTS_StateDebug_Inline(pQuestData, 4);
            pQuestData->pfCallback[8] = nullptr;
            QUESTRECORD_SetQuestState(QUESTS_GetGlobalState(pQuestArg->pGame), pQuestData->nQuest, 13);
            sub_000000014031FF00(pQuestArg->pGame, &pQuestDataEx->tPlayerGUIDs, pQuestData->nQuest);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403C8820);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403C8640);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403C86E0);
            D2GameStrc* pQuestGame = pQuestData->pGame;
            pQuestGame->pQuestControl->nState = false;
            SUNIT_IterateUnitsOfType(pQuestGame, 0, nullptr, sub_0000000140320170);
            if (!pQuestDataEx->bTimerActive)
            {
                pQuestDataEx->bTimerActive = 1;
                QUESTS_CreateTimer(pQuestData, sub_00000001403C88B0, 8);
            }
            return;
        }
        if (pQuestDataEx->nMonstersLeft <= 5)
        {
            pQuestData->nStatusFlags = 0x20;
            pQuestData->nState = 4;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403C7FF0);
            pQuestData->pfCallback[2] = nullptr;
            return;
        }
    }
    if (pQuestData->nState == 4 && pQuestDataEx->nMonstersLeft > 5)
    {
        pQuestData->nStatusFlags = 0x20;
        pQuestData->nState = 4;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403C7FF0);
    }
}

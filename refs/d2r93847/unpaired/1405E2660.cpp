// 0x00000001405E2660  Source/D2Game/Quests/a1q6.cpp
// Adapted from Iblis-Codex ACT1Q6_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a1q6.cpp) and D2MOO (MIT):
// Sisters to the Slaughter messages: Cain (265) starts the quest log or drops the player from his list, Warriv (155)
// grants the reward, Akara (148) and Kashya (150) drop the player from theirs.
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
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

struct D2Act1Quest6Strc
{
    D2QuestGUIDStrc tCainGUIDs;                      // +0x00
    int nCainGUIDCount;                              // +0x80
    D2QuestGUIDStrc tAkaraGUIDs;                     // +0x84
    int nAkaraGUIDCount;                             // +0x104
    D2QuestGUIDStrc tKashyaGUIDs;                    // +0x108
    char _unk0x188[0xD];
    unsigned char bCainActivated;                    // +0x195
};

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
    D2Act1Quest6Strc tQuestDataEx;                   // +0x20
    char _unk0x1B8[0x30];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x268[0x8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
int QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nUnitGUID);   // 0x0000000140517F30
int sub_00000001405E22A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E22A0
int sub_00000001405E2E70(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2E70

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0

// 0x00000001405E2660
void ACT1Q6_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    const int nUnitId = UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a1q6.cpp", 164);
    D2Act1Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNPCNo == 265)
    {
        if (nMessageIndex == 166)
        {
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a1q6.cpp", 171);
            pQuestDataEx->bCainActivated = 1;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405E22A0);
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 184)
        {
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tCainGUIDs, nUnitId);
        }
    }
    else if (nNPCNo == 155)
    {
        if (nMessageIndex != 183)
        {
            return;
        }

        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        D2UnitStrc* pPlayer = pQuestArg->pPlayer;
        D2GameStrc* pGame = pQuestArg->pGame;
        D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 6, 1))
        {
            return;
        }

        if (QUESTRECORD_GetQuestState(pQuestFlags, 6, 13))
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405E2E70, false);
            QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a1q6.cpp", 193);
            QUESTS_SetGlobalState(pQuestData->pGame, 6, 13);
        }

        QUESTRECORD_ClearQuestState(pQuestFlags, 6, 1);
        QUESTRECORD_SetQuestState(pQuestFlags, 6, 0);
        QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a1q6.cpp", 198));
        QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
    }
    else if (nNPCNo == 148)
    {
        if (nMessageIndex == 179)
        {
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tAkaraGUIDs, nUnitId);
        }
    }
    else if (nNPCNo == 150)
    {
        if (nMessageIndex == 181)
        {
            QUESTS_FastRemovePlayerGUID(&pQuestDataEx->tKashyaGUIDs, nUnitId);
        }
    }
}

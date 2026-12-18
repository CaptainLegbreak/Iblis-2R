// 0x00000001405E6D70  Source/D2Game/Quests/a4q1.cpp
// Adapted from Iblis-Codex ACT4Q1_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a4q1.cpp) and D2MOO (MIT):
// The Fallen Angel messages: Tyrael 670 starts the quest and 676 rewards it, Izual's ghost 675 marks him heard.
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

struct D2Act4Quest1Strc
{
    char _unk0x00[0xF];
    unsigned char bIzualGhostActivated;              // +0x0F
    char _unk0x10[0x1];
    unsigned char bTyraelActivated;                  // +0x11
    unsigned char bGhostActivated;                   // +0x12
    unsigned char bGhostSpeechDone;                  // +0x13
    char _unk0x14[0x5];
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
    D2Act4Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x39[0x1AF];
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
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0
void sub_0000000140513DE0(D2UnitStrc* pPlayer, int nQuestId);   // 0x0000000140513DE0
int sub_00000001405E6A30(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E6A30
int sub_00000001405E8720(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E8720

// 0x00000001405E6D70
void ACT4Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    D2GameStrc* pGame = pQuestData->pGame;
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    const unsigned short nMessageId = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    if (nNpcId == 367)
    {
        if (nMessageId == 670)
        {
            pQuestDataEx->bTyraelActivated = 1;
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a4q1.cpp", 184);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405E6A30);
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            return;
        }

        if (nMessageId == 676 && QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 1))
        {
            if (QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 13))
            {
                if (pQuestData->fState != 5)
                {
                    QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a4q1.cpp", 194);
                    pQuestData->pfSeqFilter(pQuestData);
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405E8720, false);
                }

                pQuestData->pfCallback[2] = nullptr;
                QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuestFilter, 13);
            }

            QUESTRECORD_SetQuestState(pFlags, pQuestData->nQuestFilter, 0);
            QUESTRECORD_ClearQuestState(pFlags, pQuestData->nQuestFilter, 1);
            QUESTRECORD_ResetIntermediateStateFlags(pFlags, pQuestData->nQuestFilter);
            sub_00000001402F34F0(pQuestArg->pPlayer, 5, 2, 0);
            sub_0000000140513DE0(pQuestArg->pPlayer, 22);
            QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a4q1.cpp", 207));
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNpcId == 406 && nMessageId == 675)
    {
        if (!pQuestDataEx->bIzualGhostActivated)
        {
            pQuestDataEx->bGhostSpeechDone = 0;
        }

        pQuestDataEx->bGhostActivated = 1;
        pQuestDataEx->bIzualGhostActivated = 1;
        QUESTRECORD_SetQuestState(pFlags, pQuestData->nQuestFilter, 5);
        if (pQuestData->fLastState != 4)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 4, nullptr, sub_00000001405E8720, true);
        }
    }
}

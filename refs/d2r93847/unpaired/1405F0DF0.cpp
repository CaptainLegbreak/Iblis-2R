// 0x00000001405F0DF0  Source/D2Game/Quests/a3q5.cpp
// Adapted from Iblis-Codex ACT3Q5_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a3q5.cpp) and D2MOO (MIT):
// The Blackened Temple messages: Ormus 594 starts it; Cain 626 takes the Khalim pieces left over and closes it.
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

struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;                      // +0x00
    unsigned char bOrmusActivated;                   // +0x04
    char _unk0x05[0x13];
};

struct D2OptionalBoolStrc
{
    bool bValue;                                     // +0x00
    bool bHasValue;                                  // +0x01

    D2OptionalBoolStrc() : bHasValue(false) {}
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
    D2Act3Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x38[0x1B0];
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
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
int ACT3Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F20A0

// 0x00000001405F0DF0
void ACT3Q5_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 0) == 1)
    {
        return;
    }

    if (nNPCNo == 255)
    {
        if (nMessageIndex == 594)
        {
            if (QUESTS_GetGlobalState(pQuestArg->pGame, 17, 13) == 1)
            {
                QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a3q5.cpp", 397);
            }
            else
            {
                QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a3q5.cpp", 401);
            }

            pQuestDataEx->bOrmusActivated = 1;
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNPCNo == 245)
    {
        if (nMessageIndex == 626 && QUESTRECORD_GetQuestState(pQuestFlags, 21, 4))
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
            {
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' yeq', D2OptionalBoolStrc());
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' rhq', D2OptionalBoolStrc());
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' rbq', D2OptionalBoolStrc());
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 1fq', D2OptionalBoolStrc());
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 2fq', D2OptionalBoolStrc());
            }

            if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 13) && pQuestData->fState != 7)
            {
                QUESTS_SetGlobalState(pQuestArg->pGame, 21, 13);
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 13, nullptr, ACT3Q5_UnitIterate_StatusCyclerEx, false);
                QUESTS_StateDebug(pQuestData, 7, "D2Game\\src\\Quests\\a3q5.cpp", 427);
            }

            pQuestData->pfSeqFilter(pQuestData);
            QUESTRECORD_SetQuestState(pQuestFlags, 21, 0);
            QUESTRECORD_ClearQuestState(pQuestFlags, 21, 4);
            QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q5.cpp", 433));
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
}

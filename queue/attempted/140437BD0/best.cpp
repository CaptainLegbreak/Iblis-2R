// Ported from D2R 93847 0x00000001405ED8C0 by tools/port93847.py (pair: shared callees, high). The 93847 comments below are kept.
// GUESSED by the order each build first uses them (check against the brief if it does not match): 0x0000000140325C50 -> 0x0000000140367AF0, 0x000000014034A330 -> 0x00000001404377F0, 0x00000001405181C0 -> 0x00000001415765C8, 0x0000000140518E80 -> 0x00000001407C0350, 0x00000001405ED210 -> 0x0000000140437910, 0x00000001405ED640 -> 0x000000014036B620, 0x00000001405ED6D0 -> 0x0000000140367870, 0x00000001405ED750 -> 0x00000001404379F0, 0x00000001405ED860 -> 0x00000001407C0760, 0x00000001405F1E50 -> 0x0000000140378CE0
// UNPAIRED markers (put this build's address there): 0x0000000140325990, 0x0000000140325C00
// INLINE? 0x0000000140325990 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325990.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140325C00 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C00.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x0000000140437BD0  Source/D2Game/Quests/a3q1.cpp
// Adapted from Iblis-Codex ACT3Q1_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a3q1.cpp) and D2MOO (MIT):
// Lam Esen's Tome messages from Alkor: 549 starts the quest, 564 takes the tome and gives the reward.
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

struct D2Act3Quest1Strc
{
    unsigned char bCanGetReward;                     // +0x00
    char _unk0x01[0xB];
    unsigned char bTomeBroughtToAlkor;               // +0x0C
    char _unk0x0D[0x3];
    int nPlayerWithTomeGUID;                         // +0x10
    char _unk0x14[0x4];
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
    D2Act3Quest1Strc tQuestDataEx;                   // +0x20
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

void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0xUNPAIRED_0000000140325990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0xUNPAIRED_0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140367AF0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x00000001404377F0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014030DF30
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140378CE0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140367AF0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140378CE0
void sub_000000014036B620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014036B620
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x00000001407C0350

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001415765C8
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x000000014032D450
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140366FF0
int ACT3Q1_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140378CE0
int sub_00000001405ED640(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014036B620
void sub_00000001405ED210(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x0000000140437910
int sub_00000001405ED750(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001404379F0
int sub_00000001405ED6D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140367870
int sub_00000001405ED860(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001407C0760

// 0x0000000140437BD0
void ACT3Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nNpcNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 17, 0) == 1 || nNpcNo != 254)
    {
        return;
    }

    if (nMessageIndex == 549)
    {
        QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a3q1.cpp", 373);
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 1, nullptr, ACT3Q1_UnitIterate_StatusCyclerEx, true);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405ED640);
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 564)
    {
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 17, 0))
        {
            return;
        }

        if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x20626262))
        {
            sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, 0x20626262, D2OptionalBoolStrc());
            pQuestDataEx->bTomeBroughtToAlkor = 1;
            pQuestDataEx->nPlayerWithTomeGUID = UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q1.cpp", 391);
            pQuestData->pfCallback[2] = sub_00000001405ED210;
        }

        if (pQuestDataEx->bCanGetReward == 1)
        {
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405ED750);
            pQuestDataEx->bCanGetReward = 0;
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405ED6D0);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405ED860);
        }

        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 13, nullptr, ACT3Q1_UnitIterate_StatusCyclerEx, false);
        QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q1.cpp", 404));
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 17, 13) || !pQuestData->bNotIntro)
        {
            return;
        }

        QUESTS_SetGlobalState(pQuestArg->pGame, 17, 13);
        if (pQuestData->fState == 5)
        {
            return;
        }

        QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a3q1.cpp", 412);
        pQuestData->pfSeqFilter(pQuestData);
    }
}

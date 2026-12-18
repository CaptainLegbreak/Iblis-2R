// Adapted from Iblis-Codex ACT1Q2_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a1q2.cpp) and D2MOO (MIT).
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

struct D2Act1Quest2Strc
{
    char _unk0x00[0x3];
    unsigned char bKashyaActivated;                  // +0x03
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x4];
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest2Strc tQuestDataEx;                   // +0x20
    char _unk0x24[0x1C4];
    D2QuestGUIDStrc tKashyaPlayerGUIDs;              // +0x1E8
    char _unk0x268[0x88];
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
void sub_000000014053D030(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nVendorId);   // 0x000000014053D030
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
int sub_00000001405DEAB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405DEAB0
int sub_00000001405E2C00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2C00

// 0x00000001405DEE10
void ACT1Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
    if (nNPCNo != 150)
    {
        return;
    }

    if (nMessageIndex == 81)
    {
        pQuestData->tQuestDataEx.bKashyaActivated = 1;
        QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a1q2.cpp", 170);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405DEAB0);
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 92)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1))
        {
            return;
        }

        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13) && pQuestData->fState != 5)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405E2C00, false);
            QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a1q2.cpp", 182);
            pQuestData->pfSeqFilter(pQuestData);
        }

        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuestFilter, 1);
        QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
        QUESTS_AddPlayerGUID(&pQuestData->tKashyaPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a1q2.cpp", 189));
        sub_000000014053D030(pQuestData->pGame, pQuestArg->pPlayer, 150);
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}

// Adapted from Iblis-Codex ACT3Q6_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a3q6.cpp) and D2MOO (MIT).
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

struct D2Act3Quest6Strc
{
    char _unk0x00[0x3];
    unsigned char bOrmusActivated;                   // +0x03
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0xC];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act3Quest6Strc tQuestDataEx;                   // +0x20
    char _unk0x24[0x1C4];
    D2QuestGUIDStrc tOrmusPlayerGUIDs;               // +0x1E8
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
int sub_00000001405F2140(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F2140

// 0x00000001405F1BB0
void ACT3Q6_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 22, 11) && QUESTRECORD_GetQuestState(pQuestFlags, 22, 0))
    {
        return;
    }

    if (nNPCNo == 255 && nMessageIndex == 628)
    {
        if (QUESTS_GetGlobalState(pQuestArg->pGame, 17, 13) == 1)
        {
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a3q6.cpp", 427);
        }
        else
        {
            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a3q6.cpp", 431);
        }

        pQuestData->tQuestDataEx.bOrmusActivated = 1;
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        return;
    }

    if (nMessageIndex >= 657 && nMessageIndex <= 663)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 11))
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 13))
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405F2140, false);
                QUESTS_StateDebug(pQuestData, 7, "D2Game\\src\\Quests\\a3q6.cpp", 445);
            }

            QUESTRECORD_ClearQuestState(pQuestFlags, 22, 11);
            QUESTS_AddPlayerGUID(&pQuestData->tOrmusPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q6.cpp", 448));
        }
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}

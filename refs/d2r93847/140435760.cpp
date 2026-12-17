// 0x00000001405E8400  Source/D2Game/Quests/a4q3.cpp
// Adapted from Iblis-Codex ACT4Q3_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a4q3.cpp) and D2MOO (MIT):
// Hell's Forge messages from Cain (246): 678 activates, 679 hands out the soulstone, 680 completes.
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

struct D2Act4Quest3Strc
{
    char _unk0x00[0x2];
    unsigned char bCainActivated;                    // +0x02
    char _unk0x03[0x19];
    unsigned char bSoulstoneAcquired;                // +0x1C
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
    D2Act4Quest3Strc tQuestDataEx;                   // +0x20
    char _unk0x3D[0x1AB];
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
int sub_00000001405E8860(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E8860
D2UnitStrc* sub_0000000140517530(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nItemCode, int nItemLevel, int nQuality, int bDroppable);   // 0x0000000140517530

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720

// 0x00000001405E8400
void ACT4Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
    D2Act4Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNPCNo == 246)
    {
        if (nMessageIndex == 678)
        {
            pQuestDataEx->bCainActivated = 1;
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a4q3.cpp", 380);
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 679)
        {
            if (sub_0000000140517530(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', 0, 2, 0))
            {
                pQuestDataEx->bCainActivated = 1;
                if (pQuestData->fState < 2)
                {
                    QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a4q3.cpp", 392);
                }

                pQuestDataEx->bSoulstoneAcquired = 1;
                sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nMessageIndex == 680)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1))
            {
                if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13) && pQuestData->fState != 5)
                {
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405E8860, false);
                    QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a4q3.cpp", 408);
                    pQuestData->pfSeqFilter(pQuestData);
                }

                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' hfh', D2OptionalBoolStrc());
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', D2OptionalBoolStrc());
                QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0);
                QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuestFilter, 1);
                QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a4q3.cpp", 416));
                sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
    }
}

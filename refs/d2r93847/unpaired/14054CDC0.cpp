// 0x000000014054CDC0  Source/D2Game/Quests/a5q3.cpp
// Adapted from Iblis-Codex ACT5Q3_Callback00_NpcActivate (1.14d, Source/D2Game/Quests/a5q3.cpp) and D2MOO (MIT):
// Prison of Ice: which speech an NPC opens with (Anya frozen, Malah's potion and scroll, Qual-Kehk).
struct D2UnitStrc;
struct D2NPCMessageTableStrc;
struct D2ItemDropStrc;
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
    union
    {
        unsigned short nNPCNo;                       // +0x28
        D2NPCMessageTableStrc* pTextControl;         // +0x28
    };
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act5Quest3Strc
{
    char _unk0x00[0xD8];
    int nDefrostPotionsInGame;                       // +0xD8
    char _unk0xDC[0x26];
    unsigned char bRewarded;                         // +0x102
};

struct D2MonsterModeEvent
{
    int nMode;                                       // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    D2UnitStrc* pOwner;                              // +0x10
    int nX;                                          // +0x18
    int nY;                                          // +0x1C
    long long nUnk20;                                // +0x20
    long long nUnk28;                                // +0x28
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
    union
    {
        D2Act5Quest3Strc tQuestDataEx;               // +0x20
        char _unk0x20[0x1C8];
    };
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

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent);   // 0x00000001404471E0
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue);   // 0x00000001404475C0
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuest, D2NPCMessageTableStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x0000000140517820
int sub_00000001405184B0(D2QuestDataStrc* pQuestData, int nPlayerGUID);   // 0x00000001405184B0
extern const int g_00000001423A07F8[];   // 0x00000001423A07F8

// 0x000000014054CDC0
void ACT5Q3_Callback00_NpcActivate(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2GameStrc* pGame = pQuestData->pGame;
    D2BitBufferStrc* pFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
    const int bRewardGranted = QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 0);
    const int bPrimaryGoalDone = QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 13);
    const unsigned short nNpcId = UNITS_GetUnitClassId(pQuestArg->pTarget, "D2Game\\src\\Quests\\a5q3.cpp", 871);
    D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNpcId == 527)
    {
        if (pQuestData->fState == 6)
        {
            D2MonsterModeEvent mode;
            sub_00000001404471E0_InitModeEvent(pQuestArg->pTarget, 12, &mode);
            sub_00000001404475C0_SetMode(pQuestArg->pGame, &mode, 1);
        }

        return;
    }

    if (nNpcId == 513)
    {
        if (pQuestData->fState == 4)
        {
            if (!ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' eci') && !pQuestDataEx->nDefrostPotionsInGame)
            {
                QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 513, 3);
            }

            return;
        }

        if ((QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 0) || QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 15))
            && !pQuestDataEx->bRewarded && QUESTRECORD_GetQuestState(pFlags, 37, 8)
            && !QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 7)
            && !ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 2rt')
            && !QUESTRECORD_GetQuestState(pFlags, 37, 8))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 513, 5);
        }
    }

    if (QUESTRECORD_GetQuestState(pFlags, pQuestData->nQuestFilter, 1))
    {
        if (nNpcId == 512 && QUESTRECORD_GetQuestState(pFlags, 37, 9))
        {
            return;
        }

        if (nNpcId == 513 && QUESTRECORD_GetQuestState(pFlags, 37, 8))
        {
            return;
        }

        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
        return;
    }

    if (sub_00000001405184B0(pQuestData, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a5q3.cpp", 923)) == 1)
    {
        QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 6);
        return;
    }

    if (bRewardGranted != 1 && (pQuestData->fState < 5 || bPrimaryGoalDone) && pQuestData->bNotIntro)
    {
        const int nIndex = g_00000001423A07F8[pQuestData->fState];
        if (nIndex != -1 && static_cast<unsigned int>(nIndex) < 10)
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
        }
    }
}

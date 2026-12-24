// 0x000000014054C810  Source/D2Game/Quests/a5q2.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex ACT5Q2_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a5q2.cpp) and D2MOO (MIT):
// Rescue on Mount Arreat messages from Qual-Kehk: 20096 starts the quest, 20110 hands out the rune reward.
struct D2UnitStrc;
struct D2ClientStrc;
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

struct D2Act5Quest2Strc
{
    char _unk0x00[0x84];
    unsigned char bQualKehkActivated;                // +0x84
    char _unk0x85[0x143];
};

struct D2GSPacketSrv5D
{
    unsigned char nHeader;                           // +0x00
    unsigned char nQuestId;                          // +0x01
    unsigned char nFlags;                            // +0x02
    unsigned char _unk0x03;
    unsigned short _unk0x04;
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
    D2Act5Quest2Strc tQuestDataEx;                   // +0x20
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

void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
D2UnitStrc* sub_0000000140517530(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwItemCode, int nItemLevel, int nQuality, int bDroppable);   // 0x0000000140517530
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_000000014047C110(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket);   // 0x000000014047C110
int sub_000000014054C600(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054C600
int sub_0000000140550740(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140550740
extern const unsigned int g_00000001423A02C0[3];   // 0x00000001423A02C0

static __forceinline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x000000014054C810
void ACT5Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo != 515)
    {
        return;
    }

    D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer);
    if (nMessageIndex == 20096)
    {
        pQuestDataEx->bQualKehkActivated = 1;
        QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a5q2.cpp", 220);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054C600);
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 20110)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1)
        {
            bool bRewardGranted = false;
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13))
            {
                if (pQuestData->fState != 5)
                {
                    QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a5q2.cpp", 259);
                    pQuestData->pfSeqFilter(pQuestData);
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_0000000140550740, false);
                }

                pQuestData->pfCallback[2] = nullptr;
            }

            int nRewards = 3;
            if (QUESTRECORD_GetQuestState(pQuestFlags, 36, 6))
            {
                nRewards = 2;
            }
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 36, 7))
            {
                nRewards = 1;
            }

            for (long long i = 0; i < nRewards; ++i)
            {
                if (sub_0000000140517530(pQuestArg->pGame, pQuestArg->pPlayer, g_00000001423A02C0[i], 0, 2, 1))
                {
                    bRewardGranted = true;
                }
            }

            if (bRewardGranted)
            {
                QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0);
                QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuestFilter, 1);
                QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, pQuestData->nQuestFilter);
                QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a5q2.cpp", 289));
                D2GSPacketSrv5D packet5D = {};
                packet5D.nHeader = 0x5D;
                packet5D.nQuestId = 0x20;
                packet5D.nFlags = 2;
                sub_000000014047C110(SUNIT_GetClientFromPlayer(pQuestArg->pPlayer), &packet5D);
            }

            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
}

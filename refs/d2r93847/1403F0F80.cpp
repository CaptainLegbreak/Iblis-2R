// 0x00000001405EFEC0  Source/D2Game/Quests/a3q4.cpp
// Adapted from Iblis-Codex ACT3Q4_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a3q4.cpp) and D2MOO (MIT):
// the Golden Bird's messages: Cain (527, 531), Alkor (534 takes the golden bird, 538 hands out the potion of life)
// and Meshif (529 trades the jade figurine for the golden bird).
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

struct D2Act3Quest4Strc
{
    char _unk0x00[0x1];
    unsigned char bWaitingForBoss;                   // +0x01
    unsigned char bBossAssigned;                     // +0x02
    char _unk0x03[0x5];
    unsigned char bTalkedToAlkor;                    // +0x08
    unsigned char bTalkedToCainOnce;                 // +0x09
    unsigned char bTalkedToCainTwice;                // +0x0A
    unsigned char bTalkedToMeshif;                   // +0x0B
    unsigned char bJadeFigurineDropPending;          // +0x0C
    char _unk0x0D[0x3];
    int nGoldenBirdsInGame;                          // +0x10
    unsigned char bJadeFigurineDropped;              // +0x14
    char _unk0x15[0x3];
    int nCurrentQuestFlag;                           // +0x18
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
    D2Act3Quest4Strc tAct3Quest4;                    // +0x20
    char _unk0x3C[0x1AC];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x268[0x8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
D2UnitStrc* sub_0000000140517530(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nItemCode, int nItemLevel, int nQuality, int bDroppable);   // 0x0000000140517530
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void sub_00000001405EC470(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405EC470
void sub_00000001405EF690(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001405EF690
void sub_00000001405EFE80(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x00000001405EFE80

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

inline void ACT3Q4_UpdatePartyQuestState(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pGame, nPartyId, sub_00000001405EC470, nullptr);
    }
}

// 0x00000001405EFEC0
void ACT3Q4_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest4Strc* pQuestDataEx = &pQuestData->tAct3Quest4;
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 0) == 1)
    {
        return;
    }

    if (nNpcId == 245)
    {
        if (nMessageIndex == 527)
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 20, 2);
            if (pQuestData->fState == 1)
            {
                QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a3q4.cpp", 450);
                pQuestDataEx->bTalkedToCainOnce = 1;
                pQuestData->pfCallback[2] = sub_00000001405EF690;
            }
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            pQuestDataEx->nCurrentQuestFlag = 2;
            ACT3Q4_UpdatePartyQuestState(pQuestArg->pGame, pQuestArg->pPlayer);
        }
        else if (nMessageIndex == 531)
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 20, 4);
            pQuestDataEx->bTalkedToCainTwice = 1;
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            pQuestDataEx->nCurrentQuestFlag = 4;
            sub_00000001405EFE80(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
    else if (nNpcId == 254)
    {
        if (nMessageIndex == 534)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g')
                && !QUESTRECORD_GetQuestState(pQuestFlags, 20, 1)
                && !QUESTRECORD_GetQuestState(pQuestFlags, 20, 0))
            {
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', D2OptionalBoolStrc());
                --pQuestDataEx->nGoldenBirdsInGame;
                if (pQuestData->bNotIntro && pQuestData->fState != 4)
                {
                    QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a3q4.cpp", 479);
                }

                QUESTRECORD_SetQuestState(pQuestFlags, 20, 1);
                pQuestDataEx->bTalkedToAlkor = 1;
                pQuestData->pfCallback[2] = sub_00000001405EF690;
                pQuestDataEx->nCurrentQuestFlag = 1;
                sub_00000001405EFE80(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nMessageIndex == 538)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 20, 0))
            {
                if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 1))
                {
                    QUESTRECORD_ClearQuestState(pQuestFlags, 20, 1);
                    sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', D2OptionalBoolStrc());
                    sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j', D2OptionalBoolStrc());
                    QUESTRECORD_SetQuestState(pQuestFlags, 20, 0);
                    QUESTRECORD_SetQuestState(pQuestFlags, 20, 13);
                    QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, pQuestData->nQuestFilter);
                    QUESTRECORD_SetQuestState(pQuestFlags, 20, 5);
                    if (pQuestData->bNotIntro)
                    {
                        QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a3q4.cpp", 509);
                    }

                    sub_0000000140517530(pQuestArg->pGame, pQuestArg->pPlayer, ' zyx', 0, 2, 1);
                    QUESTS_UpdatePlayerFlags(pQuestArg->pGame, pQuestArg->pPlayer);
                    QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q4.cpp", 513));
                }

                if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 13))
                {
                    QUESTS_SetGlobalState(pQuestArg->pGame, 20, 13);
                    pQuestData->pfSeqFilter(pQuestData);
                }
            }
        }
    }
    else if (nNpcId == 264)
    {
        if (nMessageIndex == 529)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j'))
            {
                pQuestData->pfCallback[2] = sub_00000001405EF690;
                sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j', D2OptionalBoolStrc());
                --pQuestDataEx->nGoldenBirdsInGame;
                if (sub_0000000140517530(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', 0, 2, 1))
                {
                    ++pQuestDataEx->nGoldenBirdsInGame;
                    QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a3q4.cpp", 538);
                    pQuestDataEx->bTalkedToMeshif = 1;
                    pQuestData->pfCallback[2] = sub_00000001405EF690;
                }
            }
        }
    }
}

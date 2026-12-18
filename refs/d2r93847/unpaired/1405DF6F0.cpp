// 0x00000001405DF6F0  Source/D2Game/Quests/a1q3.cpp
// Adapted from Iblis-Codex ACT1Q3_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a1q3.cpp) and D2MOO (MIT):
// Charsi's Tools of the Trade messages: 146 activates her, 163 takes the Horadric Malus and completes the quest.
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

struct D2Act1Quest3Strc
{
    char _unk0x00[0x2];
    unsigned char bCharsiIntroActivated;             // +0x02
    unsigned char bCharsiEndActivated;               // +0x03
    char _unk0x04[0x10];
    D2QuestGUIDStrc tPlayerGUIDs;                    // +0x14
    char _unk0x94[0x8];
    int nMalusCountdown;                           // +0x9C
    char _unk0xA0[0x1];
    unsigned char bStartingPlayerHasMalus;           // +0xA1
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}

    bool bValue;                                     // +0x00
    bool bHasValue;                                  // +0x01
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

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
    D2Act1Quest3Strc tQuestDataEx;                   // +0x20
    char _unk0xC4[0x244];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80

D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
void ACT1Q3_UnitIterate_SetPrimaryGoalDone(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405DD060

// 0x00000001405DF6F0
void ACT1Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pItem = ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, 0x206D6468);
    D2GameStrc* pGame = pQuestArg->pGame;
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pQuestArg->pPlayer);
    D2Act1Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNPCNo == 154)
    {
        if (nMessageIndex == 163)
        {
            D2BitBufferStrc* pQuestFlags = pPlayerData->pQuestData[pGame->nDifficulty];
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 3, 0))
            {
                QUESTS_AddPlayerGUID(&pQuestDataEx->tPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a1q3.cpp", 196));
                if (pItem)
                {
                    QUESTRECORD_SetQuestState(pQuestFlags, 3, 13);
                    QUESTRECORD_SetQuestState(pQuestFlags, 3, 1);
                    QUESTS_UpdatePlayerFlags(pQuestData->pGame, pQuestArg->pPlayer);
                    sub_0000000140518720(pQuestArg->pGame, pQuestArg->pPlayer, 0x206D6468, D2OptionalBoolStrc());
                    --pQuestDataEx->nMalusCountdown;
                    const unsigned short nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
                    if (nPartyId != 0xFFFF)
                    {
                        PARTY_IteratePartyMembers(pQuestArg->pGame, nPartyId, ACT1Q3_UnitIterate_SetPrimaryGoalDone, nullptr);
                    }

                    if (pQuestData->bNotIntro)
                    {
                        if (pQuestData->fState == 4)
                        {
                            QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a1q3.cpp", 215);
                            pQuestDataEx->bCharsiEndActivated = 1;
                            QUESTS_SetGlobalState(pQuestData->pGame, 3, 13);
                            pQuestData->pfSeqFilter(pQuestData);
                        }
                        else if (pQuestDataEx->bStartingPlayerHasMalus)
                        {
                            D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, pQuestData->nSeqId);
                            if (pQuest)
                            {
                                pQuest->pfSeqFilter(pQuest);
                            }
                        }
                    }
                }

                sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nMessageIndex == 146)
        {
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a1q3.cpp", 234);
            pQuestDataEx->bCharsiIntroActivated = 1;
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
}

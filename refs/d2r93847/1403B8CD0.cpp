// 0x00000001405A5FB0  Source/D2Game/Quests/a2q6.cpp
// Adapted from Iblis-Codex ACT2Q6_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a2q6.cpp) and D2MOO (MIT):
// Duriel died: credits the killer's party, drops the monster callbacks, remembers the room and opens Tyrael's door.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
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

struct D2Act2Quest6Strc
{
    char _unk0x00[0x1];
    unsigned char bDurielKilled;                     // +0x01
    char _unk0x02[0x3];
    unsigned char bTyraelsDoorInitialized;           // +0x05
    char _unk0x06[0x12];
    int nTyraelsDoorObjectMode;                      // +0x18
    char _unk0x1C[0x10];
    int nTyraelsDoorGUID;                            // +0x2C
    char _unk0x30[0x38];
    D2ActiveRoomStrc* pDurielRoom;                   // +0x68
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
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
    D2Act2Quest6Strc tQuestDataEx;                   // +0x20
    char _unk0x90[0x158];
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

typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void sub_0000000140078D20_DeleteLock(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg, int nUnused);   // 0x0000000140078D20
// iblis: differs 0x140078D20 is an empty body the linker folds; this caller reaches it as 1.14d's (quest, arg, 61) hook D2Game_10034_Return
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int sub_00000001405A2270(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405A2270
void sub_00000001405A1C90(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405A1C90
int ACT2Q6_UnitIterate_SetCustom1FlagForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A6500

// 0x00000001405A5FB0
void ACT2Q6_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    QUESTS_DebugOutput(pQuestData->pGame, "killed duriel for quest", "D2Game\\src\\Quests\\a2q6.cpp", 687);
    if (pQuestData->bNotIntro)
    {
        QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a2q6.cpp", 690);
        QUESTS_CreateTimer(pQuestData, sub_00000001405A2270, 8);
        if (pQuestArg->pPlayer)
        {
            D2GameStrc* pGame = pQuestArg->pGame;
            D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 0)
                && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 3)
                && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 4)
                && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 5))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 14, 5);
                const unsigned short nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
                if (nPartyId != 0xFFFF)
                {
                    PARTY_IteratePartyMembers(pQuestArg->pGame, nPartyId, sub_00000001405A1C90, nullptr);
                }

                sub_0000000140078D20_DeleteLock(pQuestData, pQuestArg, 61);
            }
        }
    }

    D2Act2Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestData->pfCallback[2] = nullptr;
    pQuestData->pfCallback[8] = nullptr;
    pQuestDataEx->bDurielKilled = 1;
    pQuestDataEx->pDurielRoom = UNITS_GetRoom(pQuestArg->pTarget);
    QUESTS_TriggerFX(pQuestData->pGame, 8);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT2Q6_UnitIterate_SetCustom1FlagForPartyMembers);
    if (!pQuestDataEx->bTyraelsDoorInitialized)
    {
        pQuestDataEx->nTyraelsDoorObjectMode = 2;
        return;
    }

    D2UnitStrc* pTyraelsDoor = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nTyraelsDoorGUID);
    if (pTyraelsDoor)
    {
        UNITS_ChangeAnimMode(pTyraelsDoor, 1);
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pQuestData->pGame->nDataSet, UNITS_GetUnitClassId(pTyraelsDoor, "D2Game\\src\\Quests\\a2q6.cpp", 722));
        EVENT_SetEvent(pQuestData->pGame, pTyraelsDoor, 1, pQuestData->pGame->dwGameFrame + (static_cast<unsigned int>(pObjectsTxtRecord->dwFrameCnt[1]) >> 8), 0, 0, 0);
    }

    pQuestDataEx->nTyraelsDoorObjectMode = 2;
}

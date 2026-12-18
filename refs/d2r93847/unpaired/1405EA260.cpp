// Adapted from Iblis-Codex OBJECTS_OperateFunction31_GidbinnDecoy (1.14d) and D2MOO's a3q3.cpp (MIT).
struct D2UnitStrc;
struct D2BitBufferStrc;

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

struct D2Act3Quest3Strc
{
    char _unk0x00[0x3];
    unsigned char bGidbinnObjectActivated;           // +0x03
    char _unk0x04[0x1];
    unsigned char bSpawnTimerStarted;                // +0x05
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0xD];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x2];
    unsigned char fState;                            // +0x14
    char _unk0x15[0xB];
    D2Act3Quest3Strc tQuestDataEx;                   // +0x20
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    void* _unk0x18;
    int nObjectIdx;                                  // +0x20
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    int dwFrameCnt[8];                               // +0x98
};

typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
int sub_00000001405EC330(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405EC330

static __forceinline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

struct D2RefusalSound
{
    D2ObjOperateFnStrc* pOp;
    bool bActive;

    __forceinline ~D2RefusalSound()
    {
        if (bActive)
        {
            SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        }
    }
};

// 0x00000001405EA260
int OBJECTS_OperateFunction31_GidbinnDecoy(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject))
    {
        return 0;
    }

    D2RefusalSound tSound = { pOp, true };
    if (!QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 19, 0)
        && !QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 19, 7)
        && !QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 19, 8))
    {
        tSound.bActive = false;
        D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pOp->pGame, 17);
        if (pQuest->bNotIntro)
        {
            if (!pQuest->fState)
            {
                pQuest->fState = 1;
            }

            UNITS_ChangeAnimMode(pOp->hObject, 1);
            const D2ObjectsTxt* pObjectsTxt = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
            EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + ((unsigned int)pObjectsTxt->dwFrameCnt[1] >> 8), 0, 0, 0);
            pQuest->tQuestDataEx.bGidbinnObjectActivated = 1;
            if (!pQuest->tQuestDataEx.bSpawnTimerStarted)
            {
                pQuest->tQuestDataEx.bSpawnTimerStarted = 1;
                QUESTS_CreateTimer(pQuest, sub_00000001405EC330, 7);
            }
            return 1;
        }
    }

    return 0;
}

// Adapted from Iblis-Codex OBJECTS_OperateFunction66_AncientsDoor (1.14d) and D2MOO's a5q5.cpp (MIT).
struct D2UnitStrc;
struct D2ActiveRoomStrc;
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

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x47];
    unsigned char bAncientsActivated;                // +0x48
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0xD];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x69[0x287];
    int nQuestFilter;                                // +0x2F0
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

void sub_00000001402F0530(D2ActiveRoomStrc* pRoom, int bSet);   // 0x00000001402F0530
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void sub_00000001405A11A0(D2ObjOperateFnStrc* pOp);   // 0x00000001405A11A0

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

// 0x0000000140546FE0
int OBJECTS_OperateFunction66_AncientsDoor(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0 && UNITS_GetUnitMode(pOp->hObject) != 2)
    {
        return 0;
    }

    D2RefusalSound tSound = { pOp, true };
    int nResult;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 35);
    D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer);
    if ((QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1))
        && (!pQuestData->bNotIntro || pQuestData->tQuestDataEx.bAncientsDefeated)
        && (!pQuestData->tQuestDataEx.bAncientsActivated || pQuestData->tQuestDataEx.bAncientsDefeated))
    {
        tSound.bActive = false;
        const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, pOp->nObjectIdx);
        if (UNITS_GetUnitMode(pOp->hObject) == 0)
        {
            UNITS_ChangeAnimMode(pOp->hObject, 1);
            sub_00000001402F0530(UNITS_GetRoom(pOp->hObject), 0);
            EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, pOp->pGame->dwGameFrame + ((unsigned int)pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
            nResult = 1;
        }
        else
        {
            sub_00000001405A11A0(pOp);
            sub_00000001402F0530(UNITS_GetRoom(pOp->hObject), 1);
            return 1;
        }
    }
    else
    {
        nResult = 0;
    }

    return nResult;
}

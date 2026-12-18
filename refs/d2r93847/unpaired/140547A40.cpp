// Adapted from Iblis-Codex OBJECTS_InitFunction66_DrehyaStartInTown and ACT5Q3_SeqCallback (1.14d,
// Source/D2Game/Quests/a5q3.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2MapAIStrc
{
    int nPathNodes;                                  // +0x00
    void* pPosition;                                 // +0x08
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

struct D2Act5Quest3Strc
{
    char _unk0x00[0x84];
    int nDrehyaState;                                // +0x84
    char _unk0x88[0x9];
    unsigned char bDrehyaMonsterInTownSpawned;       // +0x91
    char _unk0x92[0x2];
    int nDrehyaMonsterInTownGUID;                    // +0x94
    char _unk0x98[0x49];
    unsigned char bDrehyaInTownInitialized;          // +0xE1
    char _unk0xE2[0x2];
    int nDrehyaObjectInTownGUID;                     // +0xE4
    int nDrehyaObjectInTownX;                        // +0xE8
    int nDrehyaObjectInTownY;                        // +0xEC
    char _unk0xF0[0x18];
    D2MapAIStrc* pDrehyaMapAI;                       // +0x108
    char _unk0x110[0x8];
    unsigned char bDrehyaMapAIChanged;               // +0x118
};

struct D2Act5Quest4Strc
{
    char _unk0x00[0x87];
    unsigned char bNeedsToOpenPortal;                // +0x87
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x2];
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    char _unk0x1C[0x4];
    union                                            // +0x20
    {
        D2Act5Quest3Strc tAct5Quest3;
        D2Act5Quest4Strc tAct5Quest4;
        char tQuestDataEx[0x2E8];
    };
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x10];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001403DBB40(D2MapAIStrc** ppPresetMapAI, D2MapAIStrc** ppMapAI);   // 0x00000001403DBB40
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
D2MapAIStrc** AIGENERAL_GetMapAiFromUnit(D2UnitStrc* pUnit);   // 0x00000001404A5AF0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2UnitStrc* sub_0000000140518A60(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int bQuestFlags, short nMonsterId);   // 0x0000000140518A60

static __forceinline void ACT5Q3_SeqCallback(D2QuestDataStrc* pQuestData)
{
    if (pQuestData->fState < 5 && pQuestData->bNotIntro)
    {
        if (!pQuestData->fState)
        {
            pQuestData->fState = 1;
        }
    }
    else
    {
        D2QuestDataStrc* pNextQuest = QUESTS_GetQuestData(pQuestData->pGame, pQuestData->nSeqId);
        if (pNextQuest)
        {
            pNextQuest->pfSeqFilter(pNextQuest);
        }
    }
}

// 0x0000000140547A40
void OBJECTS_InitFunction66_DrehyaStartInTown(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 33);
    if (pQuestData)
    {
        D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tAct5Quest3;
        pQuestDataEx->nDrehyaObjectInTownGUID = UNITS_GetUnitId(pOp->pObject, "D2Game\\src\\Quests\\a5q3.cpp", 1403);
        pQuestDataEx->bDrehyaInTownInitialized = 1;
        pQuestDataEx->nDrehyaObjectInTownX = pOp->nX;
        pQuestDataEx->nDrehyaObjectInTownY = pOp->nY;
        switch (pQuestDataEx->nDrehyaState)
        {
        case 2:
            ACT5Q3_SeqCallback(pQuestData);
            if (!pQuestDataEx->bDrehyaMonsterInTownSpawned)
            {
                D2UnitStrc* pDrehya = sub_0000000140518A60(pOp->pGame, pOp->nX, pOp->nY, pOp->pRoom, 1, 512);
                if (pDrehya)
                {
                    pQuestDataEx->nDrehyaMonsterInTownGUID = UNITS_GetUnitId(pDrehya, "D2Game\\src\\Quests\\a5q3.cpp", 1417);
                    pQuestDataEx->bDrehyaMonsterInTownSpawned = 1;
                    D2MapAIStrc** ppMapAI = AIGENERAL_GetMapAiFromUnit(pDrehya);
                    if (pQuestDataEx->pDrehyaMapAI && pQuestDataEx->pDrehyaMapAI->pPosition && !pQuestDataEx->bDrehyaMapAIChanged)
                    {
                        sub_00000001403DBB40(&pQuestDataEx->pDrehyaMapAI, ppMapAI);
                        pQuestDataEx->bDrehyaMapAIChanged = 1;
                    }
                }
            }
            break;
        }
    }

    D2UnitStrc* pObject = pOp->pObject;
    D2GameStrc* pGame = pOp->pGame;
    D2QuestDataStrc* pOtherQuest = QUESTS_GetQuestData(pGame, 34);
    if (pOtherQuest && pOtherQuest->tAct5Quest4.bNeedsToOpenPortal)
    {
        EVENT_SetEvent(pGame, pObject, 7, pGame->dwGameFrame + 12, 0, 0, 0);
    }
}

// Tyrael's and Hadriel's scroll messages for The Hellforge/Terror's End (Act 4). From Iblis-Codex's
// ACT4Q2_Callback11_ScrollMessage (a4q2.cpp); D2R keeps the quest's extra data inside the quest data (+0x20).
struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2Act4Quest2Strc
{
    unsigned char bTalkedToTyrael;                   // +0x00
    char _unk0x01[0x54];
    unsigned char bPortalToAct5Spawned;              // +0x55
};

struct D2QuestDataStrc
{
    int nQuestNo;                                    // +0x00
    int pad0x04;
    D2GameStrc* pGame;                               // +0x08
    char pad0x10[0x10];
    D2Act4Quest2Strc tQuestDataEx;                   // +0x20
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char pad0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    char pad0x20[0x8];
    unsigned short nNPCNo;                           // +0x28
    char pad0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001405E7750(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E7750
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void sub_00000001405E5AE0(D2QuestDataStrc* pQuestData, D2Act4Quest2Strc* pQuestDataEx, D2QuestArgStrc* pQuestArg);   // 0x00000001405E5AE0

static __forceinline D2BitBufferStrc* QUESTS_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405E7A80
void ACT4Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo == 367)
    {
        if (nMessageIndex == 681)
        {
            pQuestDataEx->bTalkedToTyrael = 1;
            QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a4q2.cpp", 195);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, 0, sub_00000001405E7750);
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 684)
        {
            QUESTRECORD_ClearQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 26, 7);
        }
        else if (nMessageIndex == 20000)
        {
            if (pQuestData->pGame->nDataSet == 1)
            {
                return;
            }
            QUESTRECORD_SetQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 26, 9);
            if (!pQuestDataEx->bPortalToAct5Spawned)
            {
                sub_00000001405E5AE0(pQuestData, pQuestDataEx, pQuestArg);
            }
        }
    }
    else if (pQuestArg->nNPCNo == 246)
    {
        if (nMessageIndex == 685)
        {
            QUESTRECORD_ClearQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 26, 6);
        }
        else if (nMessageIndex == 20001)
        {
            QUESTRECORD_SetQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 26, 8);
        }
    }
}

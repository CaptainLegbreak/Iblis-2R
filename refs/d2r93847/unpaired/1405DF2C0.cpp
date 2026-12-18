// 0x00000001405DF2C0  Source/D2Game/Quests/a1q3.cpp
// Adapted from Iblis-Codex's ACT1Q3_Callback00_NpcActivate (1.14d, Source/D2Game/Quests/a1q3.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2NPCMessageTableStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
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
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    char _unk0x20[0x8];
    D2NPCMessageTableStrc* pTextControl;             // +0x28
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
};

extern const int gnAct1Quest3NpcIndices[];   // 0x00000001423A9E68

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuest, D2NPCMessageTableStrc* pTextControl, unsigned short nNpcId, int nIndex);   // 0x0000000140517820

// 0x00000001405DF2C0
void ACT1Q3_Callback00_NpcActivate(D2QuestDataStrc* pQuest, D2QuestArgStrc* pArg)
{
    D2GameStrc* pGame = pArg->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pArg->pPlayer)->pQuestData[pGame->nDifficulty];
    const int bPrimaryGoalDone = QUESTRECORD_GetQuestState(pQuestFlags, 3, 0xD);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, 3, 0);
#line 253 "D2Game\\src\\Quests\\a1q3.cpp"
    const int nNpcId = UNITS_GetUnitClassId(pArg->pTarget, __FILE__, __LINE__);
    if (bRewardGranted == 1 && !bPrimaryGoalDone)
    {
        return;
    }

    if (ITEMS_FindQuestItem(pArg->pGame, pArg->pPlayer, 0x206D6468))
    {
        if (STATLIST_GetUnitBaseStat(pArg->pPlayer, 12, 0) >= 8 && !QUESTRECORD_GetQuestState(pQuestFlags, 3, 0))
        {
            QUESTS_InitScrollTextChain(pQuest, pArg->pTextControl, nNpcId, 3);
        }
    }
    else if (bRewardGranted != 1)
    {
        if (!pQuest->fState || pQuest->fState == 4)
        {
            return;
        }

        const int nIndex = gnAct1Quest3NpcIndices[pQuest->fState];
        if (nIndex != -1 && (unsigned int)nIndex < 6)
        {
            QUESTS_InitScrollTextChain(pQuest, pArg->pTextControl, nNpcId, nIndex);
        }
    }
}

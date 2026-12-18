// 0x00000001405D90E0  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex's ACT1Q4_ActiveFilterCallback (1.14d, Source/D2Game/Quests/a1q4.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2BitBufferStrc;
struct D2QuestGUIDStrc;

struct D2Act1Quest4Strc
{
    char _unk0x00[0xC0];
    char pQuestGUID[0x84];                           // +0xC0
    char tPlayerGUIDs[1];                            // +0x144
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
    char _unk0x15[0xB];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int QUESTS_QuickCheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID);   // 0x00000001405185E0

// 0x00000001405D90E0
bool ACT1Q4_ActiveFilterCallback(D2QuestDataStrc* pQuest, unsigned short nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags)
{
    const int bPrimaryGoalDone = QUESTRECORD_GetQuestState(pQuestFlags, 4, 13);
    const int bRewardGranted = QUESTRECORD_GetQuestState(pQuestFlags, 4, 0);
    const int bRewardPending = QUESTRECORD_GetQuestState(pQuestFlags, 4, 1);
    if (nNpcId == 148)
    {
        if (pQuest->fState == 4 && !bRewardGranted && !bRewardPending)
        {
            if (ITEMS_FindQuestItem(SUNIT_GetGameFromUnit(pPlayer), pPlayer, ' skb'))
            {
                return true;
            }
        }

        if (pQuest->fState == 1 && !bRewardGranted && !bRewardPending)
        {
            return true;
        }

        if (pQuest->fState == 6 && bPrimaryGoalDone == 1 && !bRewardGranted)
        {
            return true;
        }

        if (bRewardPending)
        {
            return true;
        }
    }
    else if (nNpcId == 265)
    {
#line 1221 "D2Game\\src\\Quests\\a1q4.cpp"
        if (QUESTS_QuickCheckPlayerGUID((D2QuestGUIDStrc*)pQuest->tQuestDataEx.pQuestGUID, UNITS_GetUnitId(pPlayer, __FILE__, __LINE__)) == 1)
        {
            return true;
        }

#line 1226 "D2Game\\src\\Quests\\a1q4.cpp"
        if (!QUESTS_QuickCheckPlayerGUID((D2QuestGUIDStrc*)pQuest->tQuestDataEx.tPlayerGUIDs, UNITS_GetUnitId(pPlayer, __FILE__, __LINE__)) && bPrimaryGoalDone)
        {
            return true;
        }
    }

    return false;
}

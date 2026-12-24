// NPC 377 status check for quest record 30: true while that quest is not done (states 0 and 13 clear), or once
// state 13 of quest record 9 is set and state 0 of quest 30 is still clear.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x00000001403BA820
bool sub_00000001403BA820(D2QuestDataStrc* pQuestData, short npc, D2UnitStrc* pPlayer)
{
    if (npc != 377)
        return false;

    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pQuestData->pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);

    int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 30, 0);
    if (!bDone && !QUESTRECORD_GetQuestState(pQuestFlags, 30, 13))
        return true;

    if (QUESTRECORD_GetQuestState(pQuestFlags, 9, 13) && !bDone)
        return true;

    return false;
}

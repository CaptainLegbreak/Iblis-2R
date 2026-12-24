// NPC 408 status check: true while quest record 27 has none of states 0, 1 and 13 set, or while quest record 26
// has neither state 13 nor state 0 set.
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

// 0x00000001403EA980
bool sub_00000001403EA980(D2QuestDataStrc* pQuestData, short npc, D2UnitStrc* pPlayer)
{
    if (npc != 408)
        return false;

    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pQuestData->pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 27, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 27, 1) && !QUESTRECORD_GetQuestState(pQuestFlags, 27, 13))
        return true;

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 26, 13) && !QUESTRECORD_GetQuestState(pQuestFlags, 26, 0))
        return true;

    return false;
}

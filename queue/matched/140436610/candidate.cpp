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

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140436610
bool sub_0000000140436610(D2QuestDataStrc* pQuestData, short npc, D2UnitStrc* pPlayer)
{
    if (npc != 408)
        return false;

    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestData->pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 27, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 27, 1) && !QUESTRECORD_GetQuestState(pQuestFlags, 27, 13))
        return true;

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 26, 13) && !QUESTRECORD_GetQuestState(pQuestFlags, 26, 0))
        return true;

    return false;
}

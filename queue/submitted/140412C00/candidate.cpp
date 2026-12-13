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

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140412C00
bool sub_0000000140412C00(D2QuestDataStrc* pQuestData, short npc, D2UnitStrc* pPlayer)
{
    if (npc != 377)
        return false;

    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestData->pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);

    int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 30, 0);
    if (!bDone && !QUESTRECORD_GetQuestState(pQuestFlags, 30, 13))
        return true;

    if (QUESTRECORD_GetQuestState(pQuestFlags, 9, 13) && !bDone)
        return true;

    return false;
}

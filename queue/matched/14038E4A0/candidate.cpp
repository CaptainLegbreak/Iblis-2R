#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_000000014036BB80(D2UnitStrc* pPlayer, int nQuestId);   // 0x000000014036BB80

// QUESTRECORD_GetQuestState, inlined across files by LTCG.
inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

// Quest 35: unless the quest is done or its state 13 is set, set bit 14 of its state word and update the player.
// 0x000000014038E4A0
int sub_000000014038E4A0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer));
    D2_ASSERT(pQuestFlags);
    if (!QuestRecord_GetBit(pQuestFlags, 39, 0) && !QuestRecord_GetBit(pQuestFlags, 39, 13))
    {
        pQuestFlags->pBuffer[0x4F] |= 0x40;
        sub_000000014036BB80(pPlayer, 35);
    }
    return 0;
}

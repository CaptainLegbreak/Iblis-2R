#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140367660(D2GameStrc* pGame, D2UnitStrc* pPlayer, char nValue);   // 0x0000000140367660

// QUESTRECORD_GetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Quest 38: calls 0x140367660 with 0x22 unless its first or last state flag is set and neither state 13 nor 14 is.
// 0x000000014038C0C0
int sub_000000014038C0C0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if ((QUESTRECORD_GetQuestState(pQuestFlags, 38, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 38, 15))
        && !QUESTRECORD_GetQuestState(pQuestFlags, 38, 13) && !QUESTRECORD_GetQuestState(pQuestFlags, 38, 14))
        return 0;
    sub_0000000140367660(pGame, pPlayer, 0x22);
    return 0;
}

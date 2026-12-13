#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    unsigned char reserved[136];
    StatList* stats;                        // 0x88
    unsigned char padding[301];
    unsigned char tableIndex;               // 0x1BD
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250EA0(StatList*, int, StatRecord*); // 0x140250EA0

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// Quest 3: with neither of the first two states set, sets states 13 and 1 once the player's stat 12 is 8 or more.
// 0x0000000140422620
void sub_0000000140422620(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 3, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 3, 1))
        return;
    if (!pPlayer)
        return;
    StatRecord* pRecord = sub_00000001400F94C0(pPlayer->tableIndex, 12);
    if (!pRecord)
        return;
    StatList* pStats = pPlayer->stats;
    if (!pStats)
        return;
    if (sub_0000000140250EA0(pStats, 12 << 16, pRecord) < 8)
        return;
    QUESTRECORD_SetQuestState(pQuestFlags, 3, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 3, 1);
}

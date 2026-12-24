#include "D2Assert.h"
struct D2GameStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2UnitStrc
{
    unsigned char reserved[136];
    StatList* stats;                        // 0x88
    unsigned char padding[301];
    unsigned char tableIndex;               // 0x1BD
};
struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void STATLIST_AddStat(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x000000014006E4A0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event, a bool in other callers
void sub_0000000140320700(D2UnitStrc* pPlayer, int nQuestId);   // 0x0000000140320700

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~gnMasks[nBit & 7];
}

// Quest 17 reward: while state 1 is set, adds 5 to stat 4, announces the stat change, updates quest 15 for the
// player and clears state 1.
// 0x00000001403EBC80
int sub_00000001403EBC80(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 17, 1))
    {
        D2_ASSERT(pPlayer);
        STATLIST_AddStat(pPlayer->tableIndex, pPlayer->stats, 4, 5, 0);
        D2StatChangeEventStrc tEvent = { pPlayer, 4, 5 };
        sub_000000014006E4A0(((char*)sub_0000000140244490()) + 0x5C8, &tEvent);
        sub_0000000140320700(pPlayer, 15);
        QUESTRECORD_ClearQuestState(pQuestFlags, 17, 1);
    }
    return 0;
}

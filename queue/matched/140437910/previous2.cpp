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
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140254130(unsigned char nTableIndex, StatList* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event, a bool in other callers
void sub_000000014036BAF0(D2UnitStrc* pPlayer, int nQuestId);   // 0x000000014036BAF0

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
// 0x0000000140437910
int sub_0000000140437910(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 17, 1))
    {
        D2_ASSERT(pPlayer);
        sub_0000000140254130(pPlayer->tableIndex, pPlayer->stats, 4, 5, 0);
        D2StatChangeEventStrc tEvent = { pPlayer, 4, 5 };
        sub_00000001400780C0(((char*)sub_000000014028B4C0()) + 0x5C8, &tEvent);
        sub_000000014036BAF0(pPlayer, 15);
        QUESTRECORD_ClearQuestState(pQuestFlags, 17, 1);
    }
    return 0;
}

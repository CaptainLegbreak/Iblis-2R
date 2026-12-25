// ACT1Q4_SetMonolithOrder (a1q4.cpp). Shape from Iblis-Codex's 1.14d body (0x00592E90, credit Codex). In D2R
// QUESTS_GetGlobalSeed, SEED_RollRandomNumber and QUESTS_DebugOutput are inlined across files (LTCG), so they are
// defined inline here.
#include "D2Assert.h"

typedef unsigned int uint32_t;
typedef unsigned __int64 uint64_t;
typedef unsigned __int64 size_t;

struct D2SeedStrc
{
    uint32_t nLowSeed;                      // 0x00
    uint32_t nHighSeed;                     // 0x04
};

struct D2QuestControlStrc
{
    char unk0x00[0x24];
    D2SeedStrc pSeed;                       // 0x24
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};

struct D2Act1Quest4Strc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x20 - 0x10];
    short nStoneOrder[5];                   // 0x20
    char unk0x2A[0x2C - 0x2A];
    short nStoneCount;                      // 0x2C
};

extern "C" size_t __cdecl strlen(const char* szString);
int sub_00000001400D0630(char* szBuffer, const char* szFormat, ...);   // 0x00000001400D0630
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
extern int g_0000000141D70684;   // 0x0000000141D70684

inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->pSeed;
}

inline uint32_t SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const uint64_t nRand = (uint64_t)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (uint32_t)nRand;
    pSeed->nHighSeed = (uint32_t)(nRand >> 32);
    return (uint32_t)nRand;
}

inline void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage)
{
    if (g_0000000141D70684)
        QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pGame), szMessage);
}

// 0x00000001403CD540
void ACT1Q4_SetMonolithOrder(D2Act1Quest4Strc* pQuestDataEx)
{
    int nStones[5] = { 17, 18, 19, 20, 21 };
    char szMessage[80];

    D2_ASSERT(pQuestDataEx);

    for (int i = 0; i < 5; ++i)
    {
        pQuestDataEx->nStoneOrder[i] = 0;
    }
    pQuestDataEx->nStoneCount = 0;

    int nCounter = 0;
    const int nMax = 5;
    while (nCounter < 5)
    {
        const int nRand = SEED_RollRandomNumber(QUESTS_GetGlobalSeed(pQuestDataEx->pGame)) % nMax;
        if (!pQuestDataEx->nStoneOrder[nRand])
        {
            const int nStone = nStones[nCounter];
            sub_00000001400D0630(szMessage, "stone %d is class %d", nRand, nStone);
            QUESTS_DebugOutput(pQuestDataEx->pGame, szMessage);
            pQuestDataEx->nStoneOrder[nRand] = nStone;
            ++nCounter;
        }
    }
}

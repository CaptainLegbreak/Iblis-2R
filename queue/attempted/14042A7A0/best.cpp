// ACT1Q6_Callback03_ChangedLevel (a1q6.cpp). Shape from Iblis-Codex's 1.14d body (0x00596010, credit Codex). In D2R
// QUESTS_UnitIterate, QUESTS_DebugOutput and the QUESTRECORD bit helpers are inlined across files (LTCG), so they are
// defined inline here; the bit masks are Fog's table.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t fLastState;                     // 0x13
    uint8_t fState;                         // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x2F0 - 0x1D];
    int eFilter;                            // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nOldLevel;                          // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNewLevel;                          // 0x30
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
void sub_000000014033F500(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
void sub_000000014036AF00(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x000000014036AF00
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
int sub_000000014042A0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014042A0C0
int sub_000000014042A1B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014042A1B0
extern int g_0000000141D70684;   // 0x0000000141D70684

const uint32_t gdwBitMasks[32] =   // 0x000000014165ABB0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const unsigned int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gdwBitMasks[nBit & 7]) != 0;
}

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, uint8_t nState, SUNIT_IterateCallback pfCallback, bool bIterate)
{
    pQuestData->nStatusFlags = 0;
    pQuestData->fLastState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, pfCallback);
}

// 0x000000014042A7A0
void ACT1Q6_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNewLevel = pQuestArg->nNewLevel;
    if ((unsigned int)(nNewLevel - 34) <= 3 && pQuestData->bNotIntro)
    {
        bool bChanged = false;
        if (pQuestData->fState < 3)
        {
            QUESTS_StateDebug(pQuestData, 3);
            bChanged = true;
        }
        if (nNewLevel == 37)
        {
            if (pQuestData->fLastState < 2)
            {
                QUESTS_UnitIterate(pQuestData, 2, sub_000000014042A0C0, true);
                bChanged = true;
            }
        }
        else if (!pQuestData->fLastState)
        {
            QUESTS_UnitIterate(pQuestData, 1, sub_000000014042A0C0, false);
            bChanged = true;
        }
        if (bChanged)
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014042A1B0);
        if (g_0000000141D70684)
            sub_000000014033F500(pQuestArg->pGame, "started quest by jumping to level", 33, 4);
        return;
    }
    if (pQuestData->fState == 4 && nNewLevel == 40)
    {
        QUESTS_StateDebug(pQuestData, 5);
        return;
    }
    if (pQuestArg->nOldLevel == 1)
    {
        sub_000000014036AF00(pQuestData, pQuestArg);
        if (pQuestData->fState == 2)
        {
            D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->eFilter, 0) != 1 && QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->eFilter, 1) != 1)
            {
                QUESTS_StateDebug(pQuestData, 3);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014042A1B0);
            }
        }
    }
}

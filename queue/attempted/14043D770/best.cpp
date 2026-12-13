#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc
{
    char unk0x00[0x118];
    int dwDropCode;                         // 0x118
};
struct D2ItemStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x21 - 0x15];
    bool bDropFailed;                       // 0x21
    bool bBossKilled;                       // 0x22
    char unk0x23[0x2C - 0x23];
    bool bDropPending;                      // 0x2C
    char unk0x2D[0x30 - 0x2D];
    int nDrops;                             // 0x30
    bool bDropped;                          // 0x34
    char unk0x35[0x2B0 - 0x35];
    void* p2B0;                             // 0x2B0
    char unk0x2B8[0x2F0 - 0x2B8];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void sub_000000014033F500(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
extern int g_0000000141D70684;   // 0x0000000141D70684
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ItemStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pItemDropDesc, int nMinLevel, int nFlags);   // 0x000000014032CE10
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_000000014043C3D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014043C3D0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Boss killed: past the intro, with a pending drop, unless the player has finished the quest, drops the quest item
// from the boss. On success clears the pending drop, counts it, logs state 1 before init and moves state 0 to 1,
// running sub_000000014043C3D0 on every player; on failure flags the failed drop.
// 0x000000014043D770
void sub_000000014043D770(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (g_0000000141D70684)
        sub_000000014033F500(pQuestData->pGame, "killed boss for quest", 21, 4);
    if (!pQuestData->bNotIntro || !pQuestData->bBossKilled || !pQuestData->bDropPending)
        return;
    if (pQuestArg->pPlayer)
    {
        const int nQuest = pQuestData->nQuest;
        D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0))
            return;
    }
    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropCode = ' 43j';
    int nItemLevel;
    if (D2GAME_DropItemAtUnit(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0))
    {
        pQuestData->p2B0 = nullptr;
        ++pQuestData->nDrops;
        pQuestData->bDropPending = 0;
        pQuestData->bDropped = 1;
        if (pQuestData->nInitNo < 1)
            QUESTS_StateDebug(pQuestData, 1);
        if (pQuestData->nState == 0)
        {
            pQuestData->nState = 1;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014043C3D0);
        }
    }
    else
    {
        pQuestData->bDropFailed = 1;
    }
    pQuestData->bBossKilled = 0;
}

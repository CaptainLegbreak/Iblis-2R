// argument 6 of DropItem (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc
{
    char unk0x00[0x118];
    int dwDropItemCode;                         // 0x118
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
struct D2Act3Quest1Strc
{
    bool bDropPending;                      // 0x00
    int nDrops;                             // 0x04
    bool bDropped;                          // 0x08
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
    bool b21;                       // 0x21
    bool bBossKilled;                       // 0x22
    char unk0x23[0x2C - 0x23];
    D2Act3Quest1Strc ex;                    // 0x2C
    char unk0x38[0x2B0 - 0x38];
    void* p2B0;                             // 0x2B0
    char unk0x2B8[0x2F0 - 0x2B8];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ItemStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pItemDropDesc, int nMinLevel, int nFlags);   // 0x00000001402E3B40
// iblis: differs it returns the item, which the callers test; the third argument is a quality (2 or 7), not a unit

// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_00000001403F09D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403F09D0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const long long nBit = (long long)(nQuest * 16) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Boss killed: past the intro, with a pending drop, unless the player has finished the quest, drops the quest item
// from the boss. On success clears the pending drop, counts it, logs state 1 before init and moves state 0 to 1,
// running sub_00000001403F09D0 on every player; on failure flags the failed drop.
// 0x00000001403F1E40
void sub_00000001403F1E40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest1Strc* pQuestDataEx = &pQuestData->ex;

    
        QUESTS_StateDebug(pQuestData->pGame, "killed boss for quest");
    if (!pQuestData->bNotIntro || !pQuestData->bBossKilled || !pQuestDataEx->bDropPending)
        return;
    if (pQuestArg->pPlayer)
    {
        const int nQuest = pQuestData->nQuest;
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
        D2_ASSERT(pQuestFlags);
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0))
            return;
    }
    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropItemCode = 0x2034336A;
    int nItemLevel;
    if (DropItem(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, 0, 0))
    {
        pQuestData->p2B0 = nullptr;
        ++pQuestDataEx->nDrops;
        pQuestDataEx->bDropPending = 0;
        pQuestDataEx->bDropped = 1;
        if (pQuestData->nInitNo < 1)
            QUESTS_StateDebug_Inline(pQuestData, 1);
        if (pQuestData->nState == 0)
        {
            pQuestData->nState = 1;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403F09D0));
        }
    }
    else
    {
        pQuestData->b21 = 1;
    }
    pQuestData->bBossKilled = 0;
}

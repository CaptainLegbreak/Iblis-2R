#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc;
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    char unk0x2C[0x30 - 0x2C];
};
struct D2Act5QuestDataStrc
{
    char unk0x00[0x87];
    bool b87;                               // 0x87
    bool b88;                               // 0x88
    bool b89;                               // 0x89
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
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x20 - 0x1D];
    D2Act5QuestDataStrc tQuestDataEx;       // 0x20
    char unk0xAA[0x2F0 - 0xAA];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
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
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_0000000140340B10(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140340B10
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pBuffer[nBit >> 3] & g_dwBitMasks[static_cast<unsigned int>(nBit) & 7]) != 0;
}

// Quest 38 status: before the intro, moves to init step 5 (flagging 0x89 unless 0x88). Otherwise, unless the player has
// the quest's state 1: with quest 38's state 3, moves to state 2, and with the quest's state 2, to state 1 (flagging
// 0x87 unless 0x88), runs sub_0000000140340B10 on every player and logs state 3 or 2.
// 0x0000000140341990
void sub_0000000140341990(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5QuestDataStrc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestData->bNotIntro)
    {
        pQuestData->nInitNo = 5;
        if (!pQuestDataEx->b88)
            pQuestDataEx->b89 = 1;
        return;
    }
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 38, 3))
    {
        if (!pQuestDataEx->b88)
            pQuestDataEx->b87 = 1;
        pQuestData->nState = 2;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140340B10);
        QUESTS_StateDebug_Inline(pQuestData, 3);
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
    {
        if (!pQuestDataEx->b88)
            pQuestDataEx->b87 = 1;
        pQuestData->nState = 1;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140340B10);
        QUESTS_StateDebug_Inline(pQuestData, 2);
    }
}

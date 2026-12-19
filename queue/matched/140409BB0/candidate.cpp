#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc{int type,classId,id;};
struct PlayerList{int playerIds[32];unsigned short playerCount;};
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
    int nOldLevel;                           // 0x28 (compared here as a 32-bit value)
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    bool bActive;                               // 0x12
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x1E8-0x1D];
    PlayerList players;
    char unk26C[0x2F0-0x26C];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
// Actual full matched quest GUID-removal body; private noinline exposes genuine preserved registers.
static __declspec(noinline) void sub_000000014036AF00(D2QuestDataStrc*,D2QuestArgStrc*);
// 0x000000014036AF00
static void sub_000000014036AF00(D2QuestDataStrc* quest, D2QuestArgStrc* event)
{
    if (quest->players.playerCount <= 0) return;
    int id = !event->pPlayer ? -1 : event->pPlayer->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}

void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
// iblis: differs actual typed quest prefix shares canonicalQuest pointer ABI.
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs typed gameplay pointer roles share legacy genericpointer/callback ABI.
int sub_0000000140408FC0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140408FC0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// Actual primary source: Codex a2q1.cpp636/ACT2Q1_Callback03_ChangedLevel. Full matched GUID-removal body exposes real preservedregisters.
// 0x0000000140409BB0
void sub_0000000140409BB0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->nOldLevel != 40)
        return;
    sub_000000014036AF00(pQuestData, pQuestArg);
    if (pQuestData->nInitNo != 2)
        return;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
        return;
    QUESTS_StateDebug(pQuestData, 3);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_0000000140408FC0));
}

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
    int nOldLevel;                          // 0x28 (compared here as a 32-bit value)
    int unk0x2C;
    int nNewLevel;                          // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10;
    bool bNotIntro;                               // 0x11
    char unk0x12;
    bool nState;                               // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;                              // 0x1C
    char unk0x1D[0x1E8 - 0x1D];PlayerList players;char unk26C[0x2F0-0x26C];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
// Actual full matched quest GUID-removal body; private noinline exposes genuine preserved registers.
static __declspec(noinline) void sub_000000014031FB10(D2QuestDataStrc*,D2QuestArgStrc*);
// 0x000000014031FB10
static void sub_000000014031FB10(D2QuestDataStrc* quest, D2QuestArgStrc* event)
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
// iblis: differs actual typed quest prefix has the same pointer ABI as canonical Quest.
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs actual typed game/unit/callback pointers retain the physical pointer ABI of legacygeneric aliases.
int sub_000000014033AB60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014033AB60
int sub_000000014033AD20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014033AD20

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline bool IsArreatLevel_14033B630(int nLevel)
{
    return nLevel >= 110 && nLevel <= 112;
}
// When the player enters levels 110 to 112 with the quest started, or leaves level 109 in state 2 without its reward yet,
// moves the quest to state 3 and runs the callbacks on the game's players.
// 0x000000014033B630
void sub_000000014033B630(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (IsArreatLevel_14033B630(pQuestArg->nNewLevel))
    {
        if (!pQuestData->bNotIntro)
            return;
        if (pQuestData->nInitNo != 1 && pQuestData->nInitNo != 2)
            return;
        QUESTS_StateDebug_Inline(pQuestData, 3);
    }
    else
    {
        if (pQuestArg->nOldLevel != 109)
            return;
        sub_000000014031FB10(pQuestData, pQuestArg);
        if (pQuestData->nInitNo != 2)
            return;
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
        const int nQuest = pQuestData->nQuest;
        D2_ASSERT(pQuestFlags);
        if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
            return;
        QUESTS_StateDebug_Inline(pQuestData, 3);
        if (!pQuestData->nState)
        {
            pQuestData->nStatusFlags = 0;
            pQuestData->nState = true;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014033AB60));
        }
    }
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014033AD20));
}

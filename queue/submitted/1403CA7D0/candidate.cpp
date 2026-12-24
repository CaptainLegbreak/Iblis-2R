// ACT1Q3_SetRewardGranted (a1q3.cpp). Shape from Iblis-Codex's 1.14d body (0x00591790, credit Codex); in D2R the
// QUESTRECORD bit helpers and QUESTS_GetQuestData are inlined across files (LTCG), so they are defined inline here.
typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;
#include "D2Assert.h"

struct Game;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc
{
    int32_t id;                             // 0x00
    char unk0x04[0x12 - 0x04];
    uint8_t bActive;                        // 0x12
    char unk0x13[0x310 - 0x13];
    D2QuestDataStrc* next;                  // 0x310
};

struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;                // 0x00
};

struct Game
{
    char unk0x00[0x21D8];
    D2QuestControlStrc* quests;      // 0x21D8
};

struct D2QuestEventStrc
{
    uint8_t unk0x00;                        // 0x00
    uint8_t unk0x01;                        // 0x01
};

D2BitBufferStrc* sub_00000001402C4E80(Game* pGame, D2UnitStrc* pUnit);   // 0x00000001402C4E80
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses Game (LogQuest's prototype)
void QUESTS_DeleteItemEx(Game* pGame, D2UnitStrc* pUnit, uint32_t dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the same object, seen through the types this unit names
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    static const uint8_t m[8] = {1,2,4,8,16,32,64,128}; pQuestFlags->pBuffer[nBit >> 3] |= m[nBit & 7];
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    static const uint8_t m[8] = {1,2,4,8,16,32,64,128}; pQuestFlags->pBuffer[nBit >> 3] &= ~m[nBit & 7];
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(Game* pGame, int nQuest)
{
    if (!pGame->quests)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->quests->pFirst; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

// 0x00000001403CA7D0
void ACT1Q3_SetRewardGranted(Game* pGame, D2UnitStrc* pUnit)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pUnit);

    D2QuestEventStrc tEvent;
    tEvent.unk0x01 = 0;
    QUESTS_DeleteItemEx(pGame, pUnit, ' mdh', &tEvent);

    D2_ASSERT(pQuestFlags);

    QUESTRECORD_SetQuestState(pQuestFlags, 3, 0);
    QUESTRECORD_ClearQuestState(pQuestFlags, 3, 1);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 3, 0x0F))
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 3);
        D2_ASSERT(pQuestData);

        pQuestData->bActive = 0;
        QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pGame), "deactivated tools of trade");
    }
}

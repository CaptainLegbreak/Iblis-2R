// Quest record 30, NPC 377 message handler: options 59 and 60 set state 13 and install 0x1404128C0 as the quest's
// update callback; any other option sets state 0.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct D2UnitStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void (*QuestCallback)(D2QuestDataStrc*, D2QuestArgStrc*);

struct D2QuestDataStrc
{
    char unk0x00[0x280];
    QuestCallback pfCallback;               // 0x280
};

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
    uint16_t nMessage;                      // 0x28
    char unk0x2A[0x30 - 0x2A];
    uint16_t nOption;                       // 0x30
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_00000001404128C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001404128C0
// iblis: differs its definition names the same quest data and quest event structs Quest and Event

// Inlined across files (LTCG).
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x0000000140412900
void sub_0000000140412900(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->nMessage != 377)
        return;

    const uint16_t nOption = pQuestArg->nOption;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    if (nOption == 59 || nOption == 60)
    {
        D2_ASSERT(pQuestFlags);
        QUESTRECORD_SetQuestState(pQuestFlags, 30, 13);
        pQuestData->pfCallback = sub_00000001404128C0;
    }
    else
    {
        D2_ASSERT(pQuestFlags);
        QUESTRECORD_SetQuestState(pQuestFlags, 30, 0);
    }
}

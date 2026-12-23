#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc
{
    int nQuestNo;                       // 0x00
    D2GameStrc* pGame;                  // 0x08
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

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

// Inlined across files (LTCG).
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// On message 155 with option 0 or 1, sets the player's first quest state bit.
// 0x00000001404203C0
void sub_00000001404203C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (pQuestArg->nMessage != 155 || pQuestArg->nOption > 1)
        return;
    D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestData->pGame, (Unit_14030DF30*)pQuestArg->pPlayer));
    D2_ASSERT(pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestFlags, 0, 0);
}

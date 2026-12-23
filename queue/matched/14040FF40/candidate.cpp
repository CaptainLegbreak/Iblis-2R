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
};

struct D2QuestDataStrc
{
    char unk0x00[0x13];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2F0 - 0x15];
    int nQuest;                             // 0x2F0
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// 0x000000014040FF40
void sub_000000014040FF40(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer));
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15) && QUESTRECORD_GetQuestState(pQuestFlags, 13, 2))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 1;
    }
}

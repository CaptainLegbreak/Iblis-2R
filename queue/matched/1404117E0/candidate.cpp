// Quest callback: clears record 10 state 9, flags 0x2C/0x2D once record 10 is done, then (unless this quest's
// record has state 0 or 15) derives nState/nInitNo from record 14 states 2, 3, 4; a finished record sets byte 0x5D instead.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char unk0x00[0x13];
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x2C - 0x15];
    uint8_t pending;                            // 0x2C
    uint8_t b2D;                            // 0x2D
    char unk0x2E[0x5D - 0x2E];
    uint8_t b5D;                            // 0x5D
    char unk0x5E[0x2F0 - 0x5E];
    int nQuest;                     // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~gnMasks[nBit & 7];
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x00000001404117E0
void sub_00000001404117E0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);

    QUESTRECORD_ClearQuestState(pQuestFlags, 10, 9);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 0))
    {
        pQuestData->pending = 1;
        pQuestData->b2D = 1;
    }

    int nQuest = pQuestData->nQuest;
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15))
    {
        pQuestData->b5D = 1;
        return;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 2))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 2;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 3))
    {
        pQuestData->nState = 5;
        pQuestData->nInitNo = 5;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 4))
    {
        pQuestData->nState = 6;
        pQuestData->nInitNo = 5;
    }
}

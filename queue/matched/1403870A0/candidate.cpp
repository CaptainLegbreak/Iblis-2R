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
    int nMessage;                           // 0x28 (compared here as a 32-bit value)
    char unk0x2C[0x30 - 0x2C];
    int nOption;                            // 0x30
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
    char unk0x1D[0xA7 - 0x1D];
    bool bA7;                               // 0xA7
    bool bA8;                               // 0xA8
    bool bA9;                               // 0xA9
    char unk0xAA[0x2F0 - 0xAA];
    int nQuest;                             // 0x2F0
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
struct Unit;
struct Game;
int sub_0000000140386030(Unit* unit,Game* game,unsigned short key);   // 0x0000000140386030

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

// Quest status: done, at state 15 or at state 1 moves to state 5. Otherwise states 4, 3 and 2 set the state and
// init step (2/3, 1/3, 1/2); with none of them, the first time sub_0000000140386030 passes for the player past the
// intro, starts init step 1.
// 0x00000001403870A0
void sub_00000001403870A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    const int nQuest = pQuestData->nQuest;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 15)
        || QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 1))
    {
        pQuestData->nState = 5;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 4))
    {
        pQuestData->nState = 2;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 3))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 3;
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 2))
    {
        pQuestData->nState = 1;
        pQuestData->nInitNo = 2;
    }
    else if (sub_0000000140386030((Unit*)pQuestArg->pPlayer, (Game*)pQuestArg->pGame, 0x201) && !pQuestData->nInitNo && pQuestData->bNotIntro)
    {
        pQuestData->nInitNo = 1;
    }
}

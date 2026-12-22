extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestInfoStrc
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char unk0x15[0x28 - 0x15];
    int bQuest17Done;                       // 0x28
    uint8_t bQuest18Done;                   // 0x2C
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// QUESTS_SetGlobalState: sets a state in the game's shared quest record.
inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    D2_ASSERT(pQuestControl->pQuestFlags);
    QUESTRECORD_SetQuestState(pQuestControl->pQuestFlags, nQuest, nState);
}

// Quest 21 init from the player's record: notes quest 18's state 0 and quest 17's state 0, and once the player has
// quest 21's state 0 or 4 sets state 13 in the game's shared record and drops the intro; otherwise moves the quest to
// state 3 (init step 4, or 5 without quest 17) with state 3, or to state 2 (init step 2, or 3) with state 2.
// 0x000000014043E270
void sub_000000014043E270(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
        pQuestData->bQuest18Done = 1;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 21, 4))
    {
        QUESTS_SetGlobalState(pQuestData->pGame, 21, 13);
        pQuestData->bNotIntro = 0;
        return;
    }
    pQuestData->bQuest17Done = QUESTRECORD_GetQuestState(pQuestFlags, 17, 0);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 2))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 3))
        {
            pQuestData->nInitNo = pQuestData->bQuest17Done ? 4 : 5;
            // non-original: compiler barrier, keeps the original order of the statements around it
            _ReadWriteBarrier();
            pQuestData->nState = 3;
            return;
        }
        else
        {
            pQuestData->nState = 2;
            pQuestData->nInitNo = pQuestData->bQuest17Done ? 2 : 3;
            return;
        }
    }
    else if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 3))
    {
        pQuestData->nState = 3;
        pQuestData->nInitNo = pQuestData->bQuest17Done ? 4 : 5;
    }
}

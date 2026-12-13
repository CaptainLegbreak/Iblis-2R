// Quest callback: once state 0 of this quest's record is set for the player, also set its state 10.
// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState are inlined across files (LTCG); the setter uses the
// shared mask table at 0x14165ABB0 (as 0x1402CA820 does).
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char unk0x00[0x2F0];
    int nQuestRecordId;                     // 0x2F0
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
extern int g_000000014165ABB0[]; // 0x000000014165ABB0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit / 8] >> (nBit % 8)) & 1;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= g_000000014165ABB0[nBit & 7];
}

// 0x0000000140390F50
void sub_0000000140390F50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer);
    int nQuest = pQuestData->nQuestRecordId;
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, nQuest, 0))
        QUESTRECORD_SetQuestState(pQuestFlags, nQuest, 10);
}

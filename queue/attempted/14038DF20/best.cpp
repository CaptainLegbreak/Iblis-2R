// Quest text callback: picks the scroll text start index for the quest's NPCs from the player's quest record.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x30 - 0x15];
    uint8_t bTextShown;                     // 0x30
    char unk0x31[0x2F0 - 0x31];
    int nQuest;                             // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    D2TextHeaderStrc* pTextControl;         // 0x28
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

extern const int g_000000014164C4F0[];   // 0x000000014164C4F0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

// 0x000000014038DF20
void sub_000000014038DF20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);

    int nNpcId = -1;
    if (pQuestArg->pTarget)
        nNpcId = pQuestArg->pTarget->dwClassId;
    const int bCompleted = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0);

    if (pQuestData->bNotIntro && bCompleted)
    {
        const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13);
        switch ((short)nNpcId)
        {
        case 511:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 5))
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            else if (bState13)
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            return;
        case 512:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 7))
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            else if (bState13)
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            return;
        case 513:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 8))
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            else if (bState13)
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            return;
        case 515:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 9))
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            else if (bState13)
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            return;
        case 520:
            if (!QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 6))
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
            else if (bState13)
                sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
            return;
        }
        return;
    }

    if (!pQuestData->bNotIntro)
        return;

    if ((uint16_t)((uint16_t)nNpcId - 537) <= 2 && !pQuestData->bTextShown)
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 4);

    const int nIndex = g_000000014164C4F0[pQuestData->nInitNo];
    if (nIndex != -1 && (uint32_t)nIndex < 9)
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}

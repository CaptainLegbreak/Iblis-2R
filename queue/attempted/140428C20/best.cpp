// Quest 5 NPC text callback: picks the scroll text start index from the player's quest 5 record and whether the
// player is on the quest's pending or joined GUID list.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};

struct D2QuestGUIDListStrc
{
    int dwPlayerGUIDs[12];                  // 0x00
    uint16_t nGUIDCount;                    // 0x30
};

struct D2QuestDataStrc
{
    char unk0x00[0x11];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x20 - 0x15];
    D2QuestGUIDListStrc tPlayerGUIDs;      // 0x20
    D2QuestGUIDListStrc tPendingGUIDs;     // 0x54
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
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

extern const int g_000000014164E218[];   // 0x000000014164E218

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDListStrc* pGUIDs, int nGUID)
{
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return 1;
    }
    return 0;
}

inline int QUESTS_CheckGUID(const int* pGUIDs, int nCount, int nGUID)
{
    for (int i = 0; i < nCount; ++i)
    {
        if (pGUIDs[i] == nGUID)
            return 1;
    }
    return 0;
}

// 0x0000000140428C20
void sub_0000000140428C20(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
        return;

    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);

    const int bCompleted = QUESTRECORD_GetQuestState(pQuestFlags, 5, 0);
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, 5, 13);
    if (bCompleted && !bState13)
        return;

    int nNpcId = -1;
    if (pQuestArg->pTarget)
        nNpcId = pQuestArg->pTarget->dwClassId;

    int nGUID = -1;
    if (pQuestArg->pPlayer)
        nGUID = pQuestArg->pPlayer->id;

    if (pQuestData->nInitNo >= 4
        && !QUESTS_CheckPlayerGUID(&pQuestData->tPendingGUIDs, nGUID)
        && !QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID))
        return;

    if (QUESTS_CheckPlayerGUID(&pQuestData->tPendingGUIDs, nGUID))
    {
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 2);
        return;
    }

    if (bCompleted && bState13)
    {
        if (QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID))
            sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 3);
        return;
    }

    const int nIndex = g_000000014164E218[pQuestData->nInitNo];
    if (nIndex != -1 && (uint32_t)nIndex < 5)
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}

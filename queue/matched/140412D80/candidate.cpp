#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x310 - 0x15];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    char unk0x08[0x0C - 0x08];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct D2TextHeaderStrc;
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    D2TextHeaderStrc* pTextControl;         // 0x28
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nStartIndex);   // 0x0000000140365F90

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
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

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

// Quest 14 text for NPC 378: while the game's quest 13 is past its intro at init step 0 or 1, and quest 10 (if
// present and past its intro) is at init step 4 or later, starts the NPC's scroll text chain at index 0 unless the
// player has state 0 or 1 of quest 14.
// 0x0000000140412D80
void sub_0000000140412D80(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestData->pGame, pQuestArg->pPlayer);
    if ((unsigned short)nNpcId != 378)
        return;
    D2QuestDataStrc* pQuest13 = QUESTS_GetQuestData(pQuestData->pGame, 13);
    if (!pQuest13 || !pQuest13->bNotIntro || pQuest13->nInitNo >= 2)
        return;
    D2QuestDataStrc* pQuest10 = QUESTS_GetQuestData(pQuestData->pGame, 10);
    if (pQuest10 && pQuest10->bNotIntro && pQuest10->nInitNo < 4)
        return;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 14, 0))
        return;
    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, nNpcId, 0);
}

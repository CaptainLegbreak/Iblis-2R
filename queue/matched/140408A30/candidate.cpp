// Quest 4 text: Jerhyn's (NPC 201) while quest 8 has no state 0, and NPC 244's once quest 4 has state 14, which also
// takes the player off quest 4's list.
#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10[0x20 - 0x10];
    D2QuestGUIDStrc tGUIDs20;               // 0x20
    char unk0xA4[0xE0 - 0xA4];
    D2QuestGUIDStrc tGUIDsE0;               // 0xE0
    char unk0x164[0x310 - 0x164];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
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
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, unsigned short nNpcId, int nStartIndex);   // 0x0000000140365F90

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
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
inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ?  (unsigned int)-1 : pUnit->dwClassId;
}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return !pUnit ? (unsigned int)-1 : pUnit->id;
}
inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return 1;
    }
    return 0;
}
inline void QUESTS_RemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
        {
            if (i != pGUIDs->nGUIDCount - 1)
                pGUIDs->dwPlayerGUIDs[i] = pGUIDs->dwPlayerGUIDs[pGUIDs->nGUIDCount - 1];
            --pGUIDs->nGUIDCount;
            return;
        }
    }
}

// 0x0000000140408A30
void sub_0000000140408A30(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    if ((unsigned short)nNpcId == 201)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 8, 0))
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 201, 0);
    }
    else if ((unsigned short)nNpcId == 244)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 4, 14) && !QUESTS_CheckPlayerGUID(&pQuestData->tGUIDs20, UNITS_GetUnitId(pQuestArg->pPlayer)))
        {
            QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, 244, 1);
            D2UnitStrc* pPlayer = pQuestArg->pPlayer;
            D2QuestDataStrc* pQuest4 = QUESTS_GetQuestData(pQuestData->pGame, 4);
            QUESTS_RemovePlayerGUID(&pQuest4->tGUIDsE0, UNITS_GetUnitId(pPlayer));
        }
    }
}

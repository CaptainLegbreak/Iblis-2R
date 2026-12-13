#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc
{
    char unk0x00[0x104];
    uint8_t nSlot;                          // 0x104
};
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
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

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    uint16_t nGUIDCount;                    // 0x80
};
struct D2QuestDataStrc
{
    char unk0x00[0x20];
    uint8_t n20;                            // 0x20
    char unk0x21[0x1E8 - 0x21];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char unk0x26C[0x2F0 - 0x26C];
    int nQuest;                             // 0x2F0
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
void* GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs declared on the quest tree's unit type
void* FindItem(void* pInventory, int dwCode, unsigned char nSlot);   // 0x000000014032D450
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    const long long nCount = pGUIDs->nGUIDCount;
    if (nCount)
    {
        long long i = 0;
        const int* pGUID = pGUIDs->dwPlayerGUIDs;
        do
        {
            if (*pGUID == nGUID)
                return 1;
            ++i;
            ++pGUID;
        } while (i < nCount);
    }
    return 0;
}

inline void* QUESTS_FindPlayerItem(D2UnitStrc* pUnit, int dwCode, unsigned char nSlot)
{
    void* pInventory = GetPlayerData(pUnit);
    return FindItem(pInventory, dwCode, nSlot);
}

// Quest 20 text. Once done: text 6 for a player on the quest's list. Otherwise, besides NPC 254 at step 1 of 0x20:
// state 1 gives text 5; with the 'g34 ' item, NPC 245 gets 3 (2 at state 4), NPC 254 gets 2 unless at state 0 or 1,
// others 2; with the 'j34 ' item, NPCs 245 and 252 get 0 (7 at state 2), others 1.
// 0x000000014043C450
void sub_000000014043C450(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 0))
    {
        int nGUID = -1;
        if (pQuestArg->pPlayer)
            nGUID = pQuestArg->pPlayer->id;
        if (QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID))
            sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 6);
        return;
    }
    if (nNpcId == 254 && pQuestData->n20 == 1)
        return;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 1))
    {
        sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, 5);
        return;
    }
    int nIndex;
    if (QUESTS_FindPlayerItem(pQuestArg->pPlayer, ' 43g', pQuestArg->pGame->nSlot))
    {
        if (nNpcId == 245)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 4))
                nIndex = 2;
            else
                nIndex = 3;
        }
        else if (nNpcId == 254)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 20, 0))
                return;
            nIndex = 2;
        }
        else
        {
            nIndex = 2;
        }
    }
    else if (QUESTS_FindPlayerItem(pQuestArg->pPlayer, ' 43j', pQuestArg->pGame->nSlot))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 20, 2))
        {
            if (nNpcId == 245 || nNpcId == 252)
                nIndex = 7;
            else
                nIndex = 1;
        }
        else
        {
            if (nNpcId == 245 || nNpcId == 252)
                nIndex = 0;
            else
                nIndex = 1;
        }
    }
    else
    {
        return;
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}

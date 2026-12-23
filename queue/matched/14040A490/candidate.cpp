// Quest record 10: unless state 0 is set, a player who carries neither item 'msf ' nor 'hst ' at the game's
// difficulty adds one to quest 9's player count.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2UnitStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x34 - 0x04];
    int nPlayerCount;                       // 0x34
    char unk0x38[0x310 - 0x38];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105[0x21D8 - 0x105];
    QuestList* quests;                      // 0x21D8
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void* GetPlayerData(D2UnitStrc*);   // 0x000000014027D6D0
// iblis: differs the player is passed as this file's D2UnitStrc, the same unit structure
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (pGame->quests)
    {
        for (D2QuestDataStrc* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuestId)
                return pQuest;
        }
    }
    return nullptr;
}

inline void* QUESTS_FindPlayerItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    void* pPlayerData = GetPlayerData(pPlayer);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pPlayerData, nItemCode, nDifficulty));
}

// 0x000000014040A490
int sub_000000014040A490(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 10, 0)
        && !QUESTS_FindPlayerItem(pGame, pPlayer, ' fsm') && !QUESTS_FindPlayerItem(pGame, pPlayer, ' tsh'))
    {
        D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 9);
        if (pQuest)
            ++pQuest->nPlayerCount;
    }
    return 0;
}

// Quest record 19: unless states 0, 6, 8 or 7 are set, set state 14 when the player does not carry item code
// 'g33 ' at the game's difficulty.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Unit;
struct QuestList;
struct Game
{
    unsigned char reserved[260];
    unsigned char difficulty;               // 0x104
    unsigned char padding[8403];
    QuestList* quests;                      // 0x21D8
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void* GetPlayerData(Unit*); // 0x14027D6D0
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// 0x000000014043AFF0
int sub_000000014043AFF0(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 6)
        && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 8) && !QUESTRECORD_GetQuestState(pQuestFlags, 19, 7))
    {
        unsigned char difficulty = game->difficulty;
        void* data = GetPlayerData(player);
        if (!((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, ' 33g', difficulty)))
            QUESTRECORD_SetQuestState(pQuestFlags, 19, 14);
    }
    return 0;
}

// Tells whether a player may use a quest object, from the player's quest flags (two state bits of this quest and
// two of quest 37) and the quest's step; object 0x20F instead needs the quest active below step 5 and the 'ice '
// quest item missing.

#include "D2Assert.h"

struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Inventory;
struct Unit;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x00000001402E4180

struct Bits_140281330 { unsigned char* pData; };

extern int g_0000000141578EC0[]; // 0x0000000141578EC0

// A fixed quest's state bit, with its byte and mask worked out at compile time as LTCG did from the mask table.
#define QUEST_STATE_FIXED_14033F290(pBits, nRow, nColumn) ((pBits)->pData[((nRow) * 16 + (nColumn)) >> 3] & (1 << (((nRow) * 16 + (nColumn)) & 7)))

__forceinline int GetQuestState_14033F290(Bits_140281330* pBits, int nRow, int nColumn)
{
    D2_ASSERT(pBits);
    const int* pMasks = g_0000000141578EC0;
    long long nBit = nRow * 16 + nColumn;
    return pBits->pData[nBit >> 3] & pMasks[nBit & 7];
}

struct Game_14033F290
{
    char unk0x000[0x104];
    unsigned char nDifficulty;              // 0x104
};

struct QuestState_14033F290
{
    void* pUnk00;                           // 0x000
    Game_14033F290* pGame;                  // 0x008
    char unk0x010;                          // 0x010
    bool bActive;                           // 0x011
    char unk0x012[2];
    unsigned char nStep;                    // 0x014
    char unk0x015[0xF8 - 0x15];
    int nPending;                           // 0x0F8
    char unk0x0FC[0x2F0 - 0xFC];
    int nQuest;                             // 0x2F0
};

// 0x000000014033F290
bool sub_000000014033F290(QuestState_14033F290* pQuest, short nObject, Unit_140236970* pPlayer, Bits_140281330* pFlags)
{
    if (nObject == 0x201)
    {
        const int nQuest = pQuest->nQuest;
        const int bState1 = GetQuestState_14033F290(pFlags, nQuest, 1);
        if (bState1 && !QUEST_STATE_FIXED_14033F290(pFlags, 37, 8))
            return true;
        if (QUEST_STATE_FIXED_14033F290(pFlags, nQuest, 0))
            return false;
        if (bState1)
            return false;
        if (pQuest->nStep == 1)
            return true;
        if (pQuest->nStep != 4)
            return false;
        return pQuest->nPending == 0;
    }
    if (nObject == 0x20F)
    {
        if (!pQuest->bActive)
            return false;
        if (pQuest->nStep >= 5)
            return false;
        const unsigned char nDifficulty = pQuest->pGame->nDifficulty;
        Inventory* pInventory = (Inventory*)sub_0000000140236970(pPlayer);
        if (ITEMS_FindQuestItemInInventory(pInventory, ' eci', nDifficulty))
            return false;
        return true;
    }
    if (nObject == 0x200)
    {
        if (!GetQuestState_14033F290(pFlags, pQuest->nQuest, 1))
            return false;
        if (QUEST_STATE_FIXED_14033F290(pFlags, 37, 9))
            return false;
        return true;
    }
    return false;
}

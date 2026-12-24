// Tells whether a player may use a quest object: never once the quest's flag 1 or 2 is set; object 0xFE needs the
// first quest item (or flag 2), object 0x108 the second, object 0xF5 the second without flag 4 or else the first
// without flag 0x10.

#include "D2Assert.h"

struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Inventory;
struct Unit;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x00000001402E4180

struct QuestRecord_1403F0860
{
    char unk0x00[0x1E];
    unsigned char nFlags1E;                 // 0x1E
    char unk0x1F[0x09];
    unsigned char nFlags28;                 // 0x28
    unsigned char nFlags29;                 // 0x29
};

struct QuestRef_1403F0860
{
    QuestRecord_1403F0860* pRecord;         // 0x00
};

struct Game_1403F0860
{
    char unk0x000[0x101];
    unsigned char nType101;                 // 0x101
    char unk0x102[2];
    unsigned char nDifficulty;              // 0x104
};

struct QuestState_1403F0860
{
    void* pUnk00;                           // 0x00
    Game_1403F0860* pGame;                  // 0x08
    char unk0x10;                           // 0x10
    bool bActive;                           // 0x11
    char unk0x12;                           // 0x12
    unsigned char nProgress;                // 0x13
};

__forceinline Unit* FindQuestItem_1403F0860(QuestState_1403F0860* pQuest, Unit_140236970* pPlayer, unsigned nCode)
{
    unsigned char nDifficulty = pQuest->pGame->nDifficulty;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, nCode, nDifficulty);
}

// 0x00000001403F0860
bool sub_00000001403F0860(QuestState_1403F0860* pQuest, short nObject, Unit_140236970* pPlayer, QuestRef_1403F0860* pRef)
{
    D2_ASSERT(pRef);

    if (pRef->pRecord->nFlags28 & 1)
        return false;
    if (pRef->pRecord->nFlags28 & 2)
        return false;

    if (nObject == 0xFE)
    {
        if (FindQuestItem_1403F0860(pQuest, pPlayer, ' 43g'))
            return true;
        if (pRef->pRecord->nFlags28 & 2)
            return true;
        return false;
    }
    if (nObject == 0x108)
    {
        if (FindQuestItem_1403F0860(pQuest, pPlayer, ' 43j'))
            return true;
        return false;
    }
    if (nObject == 0xF5)
    {
        if (FindQuestItem_1403F0860(pQuest, pPlayer, ' 43j') && !(pRef->pRecord->nFlags28 & 4))
            return true;
        if (FindQuestItem_1403F0860(pQuest, pPlayer, ' 43g') && !(pRef->pRecord->nFlags28 & 0x10))
            return true;
    }
    return false;
}

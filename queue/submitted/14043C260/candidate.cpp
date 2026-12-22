// Tells whether a player may use a quest object: never once the quest's flag 1 or 2 is set; object 0xFE needs the
// first quest item (or flag 2), object 0x108 the second, object 0xF5 the second without flag 4 or else the first
// without flag 0x10.

#include "D2Assert.h"

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Inventory;
struct Unit;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x000000014032D450

struct QuestRecord_14043C260
{
    char unk0x00[0x1E];
    unsigned char nFlags1E;                 // 0x1E
    char unk0x1F[0x09];
    unsigned char nFlags28;                 // 0x28
    unsigned char nFlags29;                 // 0x29
};

struct QuestRef_14043C260
{
    QuestRecord_14043C260* pRecord;         // 0x00
};

struct Game_14043C260
{
    char unk0x000[0x101];
    unsigned char nType101;                 // 0x101
    char unk0x102[2];
    unsigned char nDifficulty;              // 0x104
};

struct QuestState_14043C260
{
    void* pUnk00;                           // 0x00
    Game_14043C260* pGame;                  // 0x08
    char unk0x10;                           // 0x10
    bool bActive;                           // 0x11
    char unk0x12;                           // 0x12
    unsigned char nProgress;                // 0x13
};

__forceinline Unit* FindQuestItem_14043C260(QuestState_14043C260* pQuest, Unit_14027D6D0* pPlayer, unsigned nCode)
{
    unsigned char nDifficulty = pQuest->pGame->nDifficulty;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, nCode, nDifficulty);
}

// 0x000000014043C260
bool sub_000000014043C260(QuestState_14043C260* pQuest, short nObject, Unit_14027D6D0* pPlayer, QuestRef_14043C260* pRef)
{
    D2_ASSERT(pRef);

    if (pRef->pRecord->nFlags28 & 1)
        return false;
    if (pRef->pRecord->nFlags28 & 2)
        return false;

    if (nObject == 0xFE)
    {
        if (FindQuestItem_14043C260(pQuest, pPlayer, ' 43g'))
            return true;
        if (pRef->pRecord->nFlags28 & 2)
            return true;
        return false;
    }
    if (nObject == 0x108)
    {
        if (FindQuestItem_14043C260(pQuest, pPlayer, ' 43j'))
            return true;
        return false;
    }
    if (nObject == 0xF5)
    {
        if (FindQuestItem_14043C260(pQuest, pPlayer, ' 43j') && !(pRef->pRecord->nFlags28 & 4))
            return true;
        if (FindQuestItem_14043C260(pQuest, pPlayer, ' 43g') && !(pRef->pRecord->nFlags28 & 0x10))
            return true;
    }
    return false;
}

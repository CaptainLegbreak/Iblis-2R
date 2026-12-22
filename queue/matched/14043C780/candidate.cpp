// Picks the state of a quest object for a player: 0 when it is not active, 5 when flag 2 is set, 11 or 13 when
// flag 1 is set; otherwise from the quest items the player carries (3/4 for the first, 1/2 for the second), or,
// with neither, from the quest's stored progress (up to 5 as is, else 6 or 7 by the game's difficulty flag).
// Always returns true.

#include "D2Assert.h"

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x000000014032D450

struct QuestRecord_14043C780
{
    char unk0x00[0x1E];
    unsigned char nFlags1E;                 // 0x1E
    char unk0x1F[0x09];
    unsigned char nFlags28;                 // 0x28
    unsigned char nFlags29;                 // 0x29
};

struct QuestRef_14043C780
{
    QuestRecord_14043C780* pRecord;         // 0x00
};

struct Game_14043C780
{
    char unk0x000[0x101];
    unsigned char nType101;                 // 0x101
    char unk0x102[2];
    unsigned char nDifficulty;              // 0x104
};

struct QuestState_14043C780
{
    void* pUnk00;                           // 0x00
    Game_14043C780* pGame;                  // 0x08
    char unk0x10;                           // 0x10
    bool bActive;                           // 0x11
    char unk0x12;                           // 0x12
    unsigned char nProgress;                // 0x13
};

// 0x000000014043C780
bool sub_000000014043C780(QuestState_14043C780* pQuest, Unit_14027D6D0* pPlayer, void* pUnused, QuestRef_14043C780* pRef, unsigned char* pState)
{
    D2_ASSERT(pRef);

    if (!(pRef->pRecord->nFlags1E & 1))
    {
        *pState = 0;
        return true;
    }
    if (pRef->pRecord->nFlags28 & 2)
    {
        *pState = 5;
        return true;
    }
    if (pRef->pRecord->nFlags28 & 1)
    {
        *pState = !(pRef->pRecord->nFlags29 & 0x20) ? 11 : 13;
        return true;
    }

    *pState = 0;
    unsigned char nDifficulty = pQuest->pGame->nDifficulty;
    Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(pPlayer));
    Unit* pFirst = ITEMS_FindQuestItemInInventory(pInventory, ' 43g', nDifficulty);
    nDifficulty = pQuest->pGame->nDifficulty;
    pInventory = static_cast<Inventory*>(sub_000000014027D6D0(pPlayer));
    Unit* pSecond = ITEMS_FindQuestItemInInventory(pInventory, ' 43j', nDifficulty);
    if (pFirst)
        *pState = (pRef->pRecord->nFlags28 & 0x10) ? 4 : 3;
    else if (pSecond)
        *pState = (pRef->pRecord->nFlags28 & 4) ? 2 : 1;
    else if (pQuest->bActive)
    {
        if (pQuest->nProgress < 6)
            *pState = pQuest->nProgress;
        else
            *pState = (pQuest->pGame->nType101 != 3) ? 7 : 6;
    }
    return true;
}

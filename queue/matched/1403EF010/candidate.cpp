// Picks the state a quest item shows for a player: from the item's flags, whether the player carries the "g33 "
// quest item, and the quest's own state; always succeeds.
#include "D2Assert.h"
struct Record_1403EF010
{
    char pad00[0x1E];
    unsigned char nFlags1E;                 // 0x1E
    char pad1F[0x26 - 0x1F];
    union
    {
        unsigned short wFlags;              // 0x26
        struct
        {
            unsigned char nFlags;           // 0x26
            unsigned char nFlags2;          // 0x27
        };
    };
};
struct Entry_1403EF010
{
    Record_1403EF010* pRecord;              // 0x00
};
struct Game_1403EF010
{
    char pad000[0x101];
    unsigned char nDifficulty;              // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nVersion;                 // 0x104
};
struct Quest_1403EF010
{
    char pad00[8];
    Game_1403EF010* pGame;                  // 0x08
    char pad10[0x20 - 0x10];
    unsigned char nState20;                 // 0x20
    char pad21[0x40 - 0x21];
    bool bDone;                             // 0x40
};
struct Unit;
struct Unit_140236970;
struct Inventory;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
Unit* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned code, unsigned char diff);   // 0x00000001402E4180

// 0x00000001403EF010
bool sub_00000001403EF010(Quest_1403EF010* pQuest, Unit* pPlayer, void* pUnused, Entry_1403EF010* pEntry, unsigned char* pState)
{
    D2_ASSERT(pEntry);
    Record_1403EF010* pRecord = pEntry->pRecord;
    if (!(pRecord->nFlags1E & 1))
    {
        *pState = 0;
        return true;
    }
    if (pRecord->nFlags & 1)
    {
        *pState = !(pRecord->nFlags2 & 0x20) ? 0x0B : 0x0D;
        return true;
    }
    *pState = 0;
    unsigned char nVersion = pQuest->pGame->nVersion;
    Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pPlayer)));
    if (ITEMS_FindQuestItemInInventory(pInventory, 0x20333367, nVersion))
    {
        *pState = 4;
        return true;
    }
    if (pQuest->bDone)
    {
        *pState = (pQuest->pGame->nDifficulty == 3) + 7;
        return true;
    }
    unsigned char nFlags = pEntry->pRecord->nFlags;
    if (nFlags & 0x40)
    {
        if (!(pEntry->pRecord->nFlags2 & 1))
            *pState = 6;
        if (pEntry->pRecord->wFlags & 0x80)
            return true;
        *pState = 5;
        return true;
    }
    if (nFlags & 0x10)
    {
        *pState = (pQuest->nState20 == 1) + 2;
        return true;
    }
    if (nFlags & 8)
    {
        *pState = 2;
        return true;
    }
    if (nFlags & 4)
        *pState = 1;
    return true;
}

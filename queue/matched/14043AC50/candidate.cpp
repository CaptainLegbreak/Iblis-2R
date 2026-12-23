// Whether an item entry passes a check for a code: never for a flagged item (bit 0); for 0xFD only when the player's
// data has no "g33 " entry and the context's mode is 1; for 0xFF when the player has one, or the item is marked
// (bit 6) and not excluded (next byte, bit 0); for 0xFC when the item is marked and not bit 7.
#include "D2Assert.h"
struct Record_14043AC50
{
    char pad00[0x26];
    unsigned char nFlags;                   // 0x26
    unsigned char nFlags2;                  // 0x27
};
struct Entry_14043AC50
{
    Record_14043AC50* pRecord;              // 0x00
};
struct Game_14043AC50
{
    char pad000[0x104];
    unsigned char nVersion;                 // 0x104
};
struct Context_14043AC50
{
    char pad00[8];
    Game_14043AC50* pGame;                  // 0x08
    char pad10[4];
    unsigned char nMode;                    // 0x14
};
struct Unit;
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

__forceinline void* HasCode_14043AC50(Context_14043AC50* pContext, Unit* pPlayer)
{
    const unsigned char nVersion = pContext->pGame->nVersion;
    void* pData = GetPlayerData(pPlayer);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pData, 0x20333367, nVersion));
}

// 0x000000014043AC50
bool sub_000000014043AC50(Context_14043AC50* pContext, unsigned short nCode, Unit* pPlayer, Entry_14043AC50* pEntry)
{
    D2_ASSERT(pEntry);
    const unsigned char nFlags = pEntry->pRecord->nFlags;
    if (nFlags & 1)
        return false;
    if (nCode == 0xFD)
    {
        if (!HasCode_14043AC50(pContext, pPlayer) && pContext->nMode == 1)
            return true;
    }
    else if (nCode == 0xFF)
    {
        if (HasCode_14043AC50(pContext, pPlayer))
            return true;
        Record_14043AC50* pRecord = pEntry->pRecord;
        if ((pRecord->nFlags & 0x40) && !(pRecord->nFlags2 & 1))
            return true;
    }
    else if (nCode == 0xFC)
    {
        if ((nFlags & 0x40) && (signed char)nFlags >= 0)
            return true;
    }
    return false;
}

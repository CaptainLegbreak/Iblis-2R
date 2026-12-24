// Whether an item entry passes a check for a code: never for a flagged item (bit 0); for 0xFD only when the player's
// data has no "g33 " entry and the context's mode is 1; for 0xFF when the player has one, or the item is marked
// (bit 6) and not excluded (next byte, bit 0); for 0xFC when the item is marked and not bit 7.
#include "D2Assert.h"
struct Record_1403EF1A0
{
    char pad00[0x26];
    unsigned char nFlags;                   // 0x26
    unsigned char nFlags2;                  // 0x27
};
struct Entry_1403EF1A0
{
    Record_1403EF1A0* pRecord;              // 0x00
};
struct Game_1403EF1A0
{
    char pad000[0x104];
    unsigned char nVersion;                 // 0x104
};
struct Context_1403EF1A0
{
    char pad00[8];
    Game_1403EF1A0* pGame;                  // 0x08
    char pad10[4];
    unsigned char nMode;                    // 0x14
};
struct Unit;
void* GetPlayerData(Unit*); // 0x0000000140236970
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x00000001402E4180

__forceinline void* HasCode_1403EF1A0(Context_1403EF1A0* pContext, Unit* pPlayer)
{
    const unsigned char nVersion = pContext->pGame->nVersion;
    void* pData = GetPlayerData(pPlayer);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pData, 0x20333367, nVersion));
}

// 0x00000001403EF1A0
bool sub_00000001403EF1A0(Context_1403EF1A0* pContext, unsigned short nCode, Unit* pPlayer, Entry_1403EF1A0* pEntry)
{
    D2_ASSERT(pEntry);
    const unsigned char nFlags = pEntry->pRecord->nFlags;
    if (nFlags & 1)
        return false;
    if (nCode == 0xFD)
    {
        if (!HasCode_1403EF1A0(pContext, pPlayer) && pContext->nMode == 1)
            return true;
    }
    else if (nCode == 0xFF)
    {
        if (HasCode_1403EF1A0(pContext, pPlayer))
            return true;
        Record_1403EF1A0* pRecord = pEntry->pRecord;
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

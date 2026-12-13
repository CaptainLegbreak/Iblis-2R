#include "D2Assert.h"

struct PlayerData_14033AA50
{
    char unk0x00[0x58];
    void* aEntries[1];                      // 0x58
};

struct Unit_14033AA50
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x8];
    PlayerData_14033AA50* pPlayerData;     // 0x10
};

struct Owner_14033AA50
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
};

// Returns the player's entry at 0x58 for the owner's slot byte; asserts the unit is a player.
// 0x000000014033AA50
void* sub_000000014033AA50(Owner_14033AA50* pOwner, Unit_14033AA50* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->aEntries[pOwner->nSlot];
}

#include "D2Assert.h"

struct PlayerData_1402EFE20
{
    char unk0x00[0x58];
    void* aEntries[1];                      // 0x58
};

struct Unit_1402EFE20
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x8];
    PlayerData_1402EFE20* pPlayerData;     // 0x10
};

struct Owner_1402EFE20
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
};

// Returns the player's entry at 0x58 for the owner's slot byte; asserts the unit is a player.
// 0x00000001402EFE20
void* sub_00000001402EFE20(Owner_1402EFE20* pOwner, Unit_1402EFE20* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->aEntries[pOwner->nSlot];
}

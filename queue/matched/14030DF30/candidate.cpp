#include "D2Assert.h"

struct PlayerData_14030DF30
{
    char unk0x00[0x40];
    void* aEntries[1];                      // 0x40
};

struct Unit_14030DF30
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x8];
    PlayerData_14030DF30* pPlayerData;     // 0x10
};

struct Owner_14030DF30
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
};

// Returns the player's entry at 0x40 for the owner's slot byte; asserts the unit is a player.
// 0x000000014030DF30
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData->aEntries[pOwner->nSlot];
}

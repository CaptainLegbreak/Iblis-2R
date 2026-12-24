// Returns the player's interaction target when the player is in interaction mode 3 with pOther (or with no unit
// when pOther is null); otherwise null.
#include "D2Assert.h"

struct PlayerData_140329DF0
{
    char unk0x000[0xF8];
    int nTargetId;                          // 0xF8
    char unk0x0FC[0x100 - 0xFC];
    unsigned char nMode;                    // 0x100
    char unk0x101[0x108 - 0x101];
    void* pTarget;                          // 0x108
};

struct Unit_140329DF0
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char unk0x0C[0x10 - 0x0C];
    PlayerData_140329DF0* pPlayerData;      // 0x10
};

// 0x0000000140329DF0
void* sub_0000000140329DF0(void* pGame, Unit_140329DF0* pUnit, Unit_140329DF0* pOther)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);

    PlayerData_140329DF0* pPlayerData = pUnit->pPlayerData;
    if (pPlayerData->nMode == 3)
    {
        unsigned int nId = (unsigned int)-1;
        if (pOther)
            nId = pOther->dwUnitId;
        if ((unsigned int)pPlayerData->nTargetId == nId)
            return pPlayerData->pTarget;
    }
    return nullptr;
}

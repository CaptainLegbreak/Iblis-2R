#include "D2Assert.h"

struct PlayerData_14023D0A0
{
    char unk0x00[0xC8];
    int nC8;                                // 0xC8
    char unk0xCC[0x04];
    int nD0;                                // 0xD0
};

struct Record_14023D0A0
{
    short* pValue;                          // 0x00
    char unk0x08[0x4C - 0x08];
    int n44;                                // 0x44
};

struct Holder_14023D0A0
{
    char unk0x00[0x08];
    Record_14023D0A0* pRecord;              // 0x08
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    PlayerData_14023D0A0* pPlayerData;      // 0x10
    char unk0x18[0x100 - 0x18];
    Holder_14023D0A0* pHolder;              // 0x100
};

// Copies two values from the player's current record into its player data.
// 0x000000014023D0A0
void sub_000000014023D0A0(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    PlayerData_14023D0A0* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    Record_14023D0A0* pRecord = pUnit->pHolder->pRecord;
    if (!pRecord)
    {
        pPlayerData->nC8 = 0;
        D2_ASSERT(pRecord);
    }
    pPlayerData->nC8 = *pRecord->pValue;
    pPlayerData->nD0 = pRecord->n44;
}

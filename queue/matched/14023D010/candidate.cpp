#include "D2Assert.h"

struct PlayerData_14023D010
{
    char unk0x00[0xC4];
    int nC4;                                // 0xC4
    char unk0xC8[0x04];
    int nCC;                                // 0xCC
};

struct Record_14023D010
{
    short* pValue;                          // 0x00
    char unk0x08[0x4C - 0x08];
    int n44;                                // 0x44
};

struct Holder_14023D010
{
    char unk0x00[0x10];
    Record_14023D010* pRecord;              // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    PlayerData_14023D010* pPlayerData;      // 0x10
    char unk0x18[0x100 - 0x18];
    Holder_14023D010* pHolder;              // 0x100
};

// Copies two values from the player's current record into its player data.
// 0x000000014023D010
void sub_000000014023D010(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    PlayerData_14023D010* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    Record_14023D010* pRecord = pUnit->pHolder->pRecord;
    if (!pRecord)
    {
        pPlayerData->nC4 = 0;
        D2_ASSERT(pRecord);
    }
    pPlayerData->nC4 = *pRecord->pValue;
    pPlayerData->nCC = pRecord->n44;
}

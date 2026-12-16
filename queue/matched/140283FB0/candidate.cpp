#include "D2Assert.h"

struct PlayerData_140283FB0
{
    char unk0x00[0xC4];
    int nC4;                                // 0xC4
    char unk0xC8[0x04];
    int nCC;                                // 0xCC
};

struct Record_140283FB0
{
    short* pValue;                          // 0x00
    char unk0x08[0x44 - 0x08];
    int n44;                                // 0x44
};

struct Holder_140283FB0
{
    char unk0x00[0x10];
    Record_140283FB0* pRecord;              // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    PlayerData_140283FB0* pPlayerData;      // 0x10
    char unk0x18[0x100 - 0x18];
    Holder_140283FB0* pHolder;              // 0x100
};

// Copies two values from the player's current record into its player data.
// 0x0000000140283FB0
void sub_0000000140283FB0(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    PlayerData_140283FB0* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    Record_140283FB0* pRecord = pUnit->pHolder->pRecord;
    if (!pRecord)
    {
        pPlayerData->nC4 = 0;
        D2_ASSERT(pRecord);
    }
    pPlayerData->nC4 = *pRecord->pValue;
    pPlayerData->nCC = pRecord->n44;
}

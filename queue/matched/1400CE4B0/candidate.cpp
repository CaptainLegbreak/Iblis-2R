struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned short wFlags;                  // +0x1A
    char _unk0x1C[0x38 - 0x1C];
    unsigned short wValue;                  // +0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    unsigned int dwClassId;                 // +0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // +0x10
};

unsigned short sub_00000001401AB580(int nValue);   // 0x00000001401AB580

static inline D2MonsterDataStrc* GetMonsterData_1400CE4B0(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

// 0x00000001400CE4B0
void sub_00000001400CE4B0(void* pGame, D2UnitStrc* pUnit, void* pStatList, int nStat, int nOldValue, int nNewValue)
{
    if (!pUnit)
        return;

    if ((nStat & 0xFFFF0000) != 0x16F0000)
        return;

    D2MonsterDataStrc* pMonsterData = GetMonsterData_1400CE4B0(pUnit);
    if (!pMonsterData || !(pMonsterData->wFlags & 0x200))
        return;

    unsigned short wValue = sub_00000001401AB580(nNewValue);
    pMonsterData = GetMonsterData_1400CE4B0(pUnit);
    if (pMonsterData)
        pMonsterData->wValue = wValue;
}

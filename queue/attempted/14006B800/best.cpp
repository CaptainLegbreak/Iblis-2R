struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char _unk0x08[0x1B5];                   // 0x08
    unsigned char tableIndex;               // 0x1BD
};

struct MonsterRecord
{
    char _unk0x00[0x68];                    // 0x00
    short nLevel;                           // 0x68
};

int sub_000000014024D2D0(void* p, int n);   // 0x000000014024D2D0
MonsterRecord* sub_00000001400670E0(unsigned char nTableIndex, int nClassId);   // 0x00000001400670E0

// Inlined across files (LTCG).
inline MonsterRecord* UNITS_GetMonsterRecord(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return sub_00000001400670E0(0, -1);

    return sub_00000001400670E0(pUnit->tableIndex, (short)pUnit->dwClassId);
}

// 0x000000014006B800
int sub_000000014006B800(void* pGame, D2UnitStrc* pUnit)
{
    return sub_000000014024D2D0(pUnit, 0) && UNITS_GetMonsterRecord(pUnit)->nLevel != 0;
}

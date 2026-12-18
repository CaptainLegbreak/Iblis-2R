struct D2MonStats2Txt { unsigned char pad0[0x15]; unsigned char nComponentCount[16]; unsigned char pad25; unsigned char aComponents[16][12]; };
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char, int); // 0x00000001400975B0
struct D2UnitStrc;
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc*, const char*, int); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc*); // 0x000000014034A0E0
// 0x00000001403CBEA0
int MONSTERRAND_GetComponentVariantCount(D2UnitStrc* pMonster, unsigned nComponent)
{
    if (!pMonster || UNITS_GetUnitType(pMonster) != 1 || nComponent >= 16)
        return 0;
    const int nMonsterId = UNITS_GetUnitClassId(pMonster, "D2Common\\src\\Monsters\\MonsterRand.cpp", 81);
    const D2MonStats2Txt* pStats = DATATBLS_GetMonStats2TxtRecord(UNITS_GetDataSet(pMonster), nMonsterId);
    if (!pStats)
        return 0;
    return pStats->nComponentCount[nComponent];
}

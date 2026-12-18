struct D2MonsterDataStrc
{
    unsigned char pad0000[8];
    unsigned char nComponent[16];
};
struct D2UnitStrc
{
    unsigned char pad0000[0x10];
    D2MonsterDataStrc* pMonsterData;
};
struct D2ItemsTxt
{
    unsigned char pad0000[0x13F];
    unsigned char nLightRadius;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
unsigned int MONSTERS_GetComponentCode(D2UnitStrc* pUnit, unsigned int nSlot, unsigned int nComponent); // 0x00000001403CBB70
const D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned int nDataSet, unsigned int nCode, int* pItemId); // 0x0000000140314070
bool AssertMonsterType(const bool* pResult, ...); // 0x0000000140096920
bool AssertMonsterData(const bool* pResult, ...); // 0x0000000140096D30
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403AE800
unsigned char MONSTERS_GetMaximalLightRadius(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return 0;

    unsigned char nLightRadius = 0;
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        const bool bValid = false;
        if (AssertMonsterType(&bValid))
            __debugbreak();
    }
    if (UNITS_GetUnitType(pUnit) != 1)
        return 0;
    if (!pUnit->pMonsterData)
    {
        const bool bValid = false;
        if (AssertMonsterData(&bValid))
            __debugbreak();
    }
    const auto* pData = pUnit->pMonsterData;
    if (!pData)
        return 0;
    const auto* pComponents = pData->nComponent;
    if (!pComponents)
        return 0;

    for (int i = 0; i < 16; ++i)
    {
        const unsigned int nCode = MONSTERS_GetComponentCode(pUnit, static_cast<unsigned char>(i), pComponents[i]);
        if (nCode && nCode != 0x2074696C && nCode != 0x2064656D && nCode != 0x20797668)
        {
            const unsigned int nDataSet = UNITS_GetDataSet(pUnit);
            int nItemId;
            const auto* pItemsTxt = DATATBLS_GetItemRecordFromItemCode(nDataSet, nCode, &nItemId);
            if (pItemsTxt && pItemsTxt->nLightRadius > nLightRadius)
                nLightRadius = pItemsTxt->nLightRadius;
        }
    }
    return nLightRadius;
}

// Adapted to the build 93847 monster record layout; classic monster
// unit type and data-table conventions follow D2MOO (MIT).
struct D2UnitStrc;

struct D2MonStatsTxt
{
    unsigned char pad0[0x80];
    short wAllowedEquipmentType1;
    short wAllowedEquipmentType2;
};

const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char, int);  // 0x00000001400976E0
int UNITS_GetUnitClassId(D2UnitStrc*, const char*, int);  // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc*);  // 0x000000014034B9D0

// 0x00000001403AEB70
void UNITS_GetAllowedEquipmentItemTypes(D2UnitStrc* pUnit, int* pFirstType, int* pSecondType)
{
    constexpr int UNIT_MONSTER = 1;
    if (pUnit && UNITS_GetUnitType(pUnit) == UNIT_MONSTER)
    {
#line 792 "D2Common\\src\\Monsters\\Monsters.cpp"
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
        if (const auto* pMonStats = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId))
        {
            *pFirstType = pMonStats->wAllowedEquipmentType1;
            *pSecondType = pMonStats->wAllowedEquipmentType2;
            return;
        }
    }

    *pFirstType = -1;
    *pSecondType = -1;
}


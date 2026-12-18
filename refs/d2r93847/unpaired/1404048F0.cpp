struct D2GameStrc;
struct D2UnitStrc;

D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
bool sub_0000000140489B70(D2GameStrc* pGame, int nLevelId);   // 0x0000000140489B70

// 0x00000001404048F0
bool sub_00000001404048F0(void* pUnused, D2UnitStrc* pUnit, int nLevelId)
{
    return sub_0000000140489B70(SUNIT_GetGameFromUnit(pUnit), nLevelId);
}

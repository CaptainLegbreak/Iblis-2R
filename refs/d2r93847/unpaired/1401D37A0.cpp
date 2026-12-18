// DebugPanel.cpp: runs the game-side lookup 0x140429110 (type, id) for a unit that passes 0x14008D410.

struct D2UnitStrc;

bool sub_000000014008D410(D2UnitStrc* pUnit);   // 0x000000014008D410
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_0000000140429110(int nUnitType, int nUnitId);   // 0x0000000140429110

// 0x00000001401D37A0
int sub_00000001401D37A0(D2UnitStrc* pUnit)
{
    if (!pUnit || !sub_000000014008D410(pUnit))
    {
        return 0;
    }

#line 370 "D2Client\\src\\Debug\\DebugPanel.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pUnit);
    return sub_0000000140429110(nUnitType, nUnitId);
}

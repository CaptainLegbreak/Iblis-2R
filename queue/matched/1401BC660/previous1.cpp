struct D2UnitStrc { int dwUnitType; int dwClassId; unsigned int dwUnitId; };
struct D2StatListStrc;
D2StatListStrc* sub_0000000140253420(unsigned int nFlags, unsigned int nTimeout, int nType, unsigned int nId); // 0x0000000140253420
void sub_00000001401BC4F0(D2UnitStrc*, int, D2StatListStrc*); // 0x00000001401BC4F0
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfRemove)(D2UnitStrc*, int, D2StatListStrc*)); // 0x0000000140255AD0
void sub_0000000140253E30(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset); // 0x0000000140253E30
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit) return 6;
    return pUnit->dwUnitType;
}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit) return -1;
    return pUnit->dwUnitId;
}
// 0x00000001401BC660
void sub_00000001401BC660(D2UnitStrc* pUnit)
{
    D2StatListStrc* pList = sub_0000000140253420(6, 50, UNITS_GetUnitType(pUnit), UNITS_GetUnitId(pUnit));
    if (pList)
    {
        sub_0000000140255AD0(pList, sub_00000001401BC4F0);
        sub_0000000140253E30(pUnit, pList, 1);
    }
}

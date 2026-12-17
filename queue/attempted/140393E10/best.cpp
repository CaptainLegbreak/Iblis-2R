// iblis: std:c++17
struct D2UnitStrc { unsigned int dwUnitType; int dwClassId; unsigned int dwUnitId; int nMode; char unknown[0x124-0x10]; unsigned int dwFlags; unsigned int dwFlagsEx; };
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId); // 0x00000001400F94C0
void sub_00000001403AEE60(unsigned char nVersion, D2UnitStrc* pUnit, int nArg, void* pOutput); // 0x00000001403AEE60
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
// Inlined Units.cpp death-mode predicate.
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0: return pUnit->nMode == 0 || pUnit->nMode == 17;
    case 1: return pUnit->nMode == 0 || pUnit->nMode == 12;
    default: return pUnit->dwFlagsEx & 0x4000000;
    }
}
// 0x0000000140393E10
void sub_0000000140393E10(unsigned char nVersion, D2UnitStrc* pUnit, int nArg, void* pOutput)
{
    if (pUnit && static_cast<unsigned int>(UNITS_GetUnitType(pUnit)) <= 1 && !(pUnit->dwFlags & 0x10000) && !UNITS_IsDead(pUnit) && pOutput)
        sub_00000001400F94C0(nVersion, 0x54);
    sub_00000001403AEE60(nVersion, pUnit, nArg, pOutput);
}

struct D2UnitStrc;

// The shared path layout currently stops before the target fields.
struct D2DynamicPathStrc
{
    unsigned char pad0[0x70];
    D2UnitStrc* pTargetUnit;
    int dwTargetType;
    int dwTargetId;
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// Adapted from D2MOO's classic PATH_SetTargetUnit (MIT).
// 0x0000000140342920
void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    pPath->pTargetUnit = pUnit;
    if (pUnit)
    {
        pPath->dwTargetType = UNITS_GetUnitType(pUnit);
#line 2637 "D2Common\\src\\Path\\Path.cpp"
        pPath->dwTargetId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    }
}


struct D2UnitStrc
{
    int dwUnitType;                 // 0x00
    int dwClassId;                  // 0x04
};

// 0x00000001401FB2C0
int sub_00000001401FB2C0(void* pContext, D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->dwClassId == 0x1D4)
        return 1;
    return 0;
}

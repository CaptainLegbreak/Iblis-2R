struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[4];
    int mode;                         // 0x00C
    char pad010[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

struct Unit;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0

// Unit-search callback: keeps the closest live target (by the distance helper) that is not the searcher.
// 0x00000001401347A0
int sub_00000001401347A0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppBest, int* pnBest)
{
    if (pUnit == pTarget || !pTarget)
        return 0;
    if (pTarget->dwUnitType != 0)
    {
        if (pTarget->dwUnitType != 1)
            return 0;
        if (pTarget->dwClassId == 0x95 || pTarget->dwClassId == 0x22C)
            return 0;
    }
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return 0;
    bool bDead;
    switch (pUnit->dwUnitType)
    {
    case 0:
        bDead = !pUnit->mode || pUnit->mode == 0x11;
        break;
    case 1:
        bDead = !pUnit->mode || pUnit->mode == 0xC;
        break;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 0;
        bDead = false;
        break;
    }
    if (bDead)
        return 0;
    int nDistance = UNITS_GetDistanceToOtherUnit((D2UnitStrc*)((Unit*)pUnit), (D2UnitStrc*)pTarget);
    if (nDistance < *pnBest)
    {
        *ppBest = pTarget;
        *pnBest = nDistance;
    }
    return 0;
}

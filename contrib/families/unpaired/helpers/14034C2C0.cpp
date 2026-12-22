struct D2UnitStrc
{
    unsigned int dwUnitType;                // +0x00
    char pad04[0x8];
    unsigned int dwAnimMode;                // +0x0C
    char pad10[0x114];
    unsigned int dwFlags;                   // +0x124
    unsigned int dwFlags2;                  // +0x128
};
// 93847: 0x000000014034C2C0 (no function here; every other marker is this build's)
int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17;
    case 1:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12;
    default:
        if (pUnit->dwFlags2 & 0x4000000)
            return 1;
        return 0;
    }
}

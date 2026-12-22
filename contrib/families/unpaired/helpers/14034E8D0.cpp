struct D2UnitStrc
{
    char pad00[0x124];
    unsigned int dwFlags;                   // +0x124
};
// 93847: 0x000000014034E8D0 (no function here; every other marker is this build's)
void UNITS_SetSummonedFlag(D2UnitStrc* pUnit, int bSet)
{
    if (bSet)
        pUnit->dwFlags |= 0x4000000;
    else
        pUnit->dwFlags &= ~0x4000000;
}

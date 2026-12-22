struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char pad00[0x70];
    D2UnitStrc* pTargetUnit;                // +0x70
};
// 93847: 0x0000000140341A40 (no function here; every other marker is this build's)
D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->pTargetUnit : nullptr;
}

struct D2DynamicPathStrc;
int PATH_GetXPosition(const D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(const D2DynamicPathStrc* pPath); // 0x0000000140341A30
void __debugbreak();
#pragma intrinsic(__debugbreak)
static __forceinline int AbsDiff(int n)
{
    return n < 0 ? -n : n;
}
struct D2UnitStrc;
const D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit); // 0x000000014034AE80
bool AssertUnit(const bool* pCheck, ...); // 0x0000000140595490
bool AssertPath(const bool* pCheck, ...); // 0x00000001405954C0

// 0x0000000140596980
unsigned int AIUTIL_GetDistanceToCoordinates(D2UnitStrc* pUnit, int nX, int nY)
{
    if (!pUnit)
    {
        const bool bValid = pUnit != nullptr;
        if (AssertUnit(&bValid))
            __debugbreak();
    }
    const auto* pPath = UNITS_GetDynamicPath(pUnit);
    if (!pPath)
    {
        const bool bValid = pPath != nullptr;
        if (AssertPath(&bValid))
            __debugbreak();
    }
    const int nXDiff = AbsDiff(PATH_GetXPosition(pPath) - nX);
    const int nYDiff = AbsDiff(PATH_GetYPosition(pPath) - nY);
    if (nXDiff > nYDiff)
        return (nYDiff + 2 * nXDiff) / 2;
    return (nXDiff + 2 * nYDiff) / 2;
}

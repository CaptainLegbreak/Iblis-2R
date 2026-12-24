extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F7F840_Row
{
    int nValue, nUnused04, nUnused08;
};
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830

namespace
{
// Returns the signed component selected by one of six axis directions, or 1 for an unknown direction. The verified
// body sits in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140E84570
__declspec(noinline) int sub_0000000140E84570(int axis, int index)
{
    sub_0000000140F7F840_Row v = g_0000000141C37830[index];
    int result = 1;
    switch (axis)
    {
    case 0: return -v.nValue;
    case 1: return v.nValue;
    case 2: return -v.nUnused04;
    case 3: return v.nUnused04;
    case 4: return v.nUnused08;
    case 5: result = -v.nUnused08; break;
    default: break;
    }
    return result;
}
}

struct sub_0000000140E84450_Axis
{
    float aValues[3];
};

// Builds a unit axis vector: the component picked by the direction is +1 or -1, the others 0.
// 0x0000000140E84450
sub_0000000140E84450_Axis sub_0000000140E84450(int nFirst, int nSecond)
{
    int nAxis = sub_0000000140E84570(nFirst, nSecond);
    sub_0000000140E84450_Axis tAxis = {};
    tAxis.aValues[static_cast<unsigned int>(abs(nAxis) - 1)] = static_cast<float>(nAxis < 0 ? -1 : 1);
    return tAxis;
}

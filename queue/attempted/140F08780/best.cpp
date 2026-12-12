extern "C" int abs(int n);
#pragma intrinsic(abs)

struct sub_0000000140F08780_Axis
{
    float aValues[3];
};

// 0x0000000140F088A0
int sub_0000000140F088A0(int nFirst, int nSecond);

// 0x0000000140F08780
sub_0000000140F08780_Axis sub_0000000140F08780(int nFirst, int nSecond)
{
    int nAxis = sub_0000000140F088A0(nFirst, nSecond);
    sub_0000000140F08780_Axis tAxis = {};
    tAxis.aValues[abs(nAxis) - 1] = static_cast<float>(nAxis < 0 ? -1 : 1);
    return tAxis;
}

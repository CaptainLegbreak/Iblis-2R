struct Vec3_140F08D70
{
    float a[3];
};

struct Axes_140F08940
{
    int a[3];                               // 1-based source axis per output axis, negative to flip it
};
Axes_140F08940 sub_0000000140F08940(int nFrom, int nTo, bool bKeepSign);   // 0x0000000140F08940

extern const signed char g_00000001416CE898[16][2];     // 0x00000001416CE898
extern const unsigned char g_00000001416CE8B8[16][2];   // 0x00000001416CE8B8

// Converts a vector between two of the axis conventions: the first four share x and only map y and z through the
// tables; the others go through the general axis map.
// 0x0000000140F08D70
Vec3_140F08D70 sub_0000000140F08D70(int nFrom, int nTo, const Vec3_140F08D70& v, bool bKeepSign)
{
    if (nFrom == nTo)
        return v;
    Vec3_140F08D70 tResult;
    if (nFrom < 4 && nTo < 4)
    {
        int k = nFrom * 4 + nTo;
        float fY = (g_00000001416CE898[k][0] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        float fZ = (g_00000001416CE898[k][1] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        tResult.a[2] = fZ * v.a[g_00000001416CE8B8[k][1]];
        tResult.a[0] = v.a[0];
        tResult.a[1] = fY * v.a[g_00000001416CE8B8[k][0]];
    }
    else
    {
        Axes_140F08940 tAxes = sub_0000000140F08940(nFrom, nTo, bKeepSign);
        int nX = tAxes.a[0] < 0 ? -1 : 1;
        int nY = tAxes.a[1] < 0 ? -1 : 1;
        int nZ = tAxes.a[2] < 0 ? -1 : 1;
        int iX = tAxes.a[0] < 0 ? -tAxes.a[0] : tAxes.a[0];
        int iY = tAxes.a[1] < 0 ? -tAxes.a[1] : tAxes.a[1];
        int iZ = tAxes.a[2] < 0 ? -tAxes.a[2] : tAxes.a[2];
        tResult.a[0] = (float)nX * v.a[iX - 1];
        tResult.a[2] = (float)nZ * v.a[iZ - 1];
        tResult.a[1] = (float)nY * v.a[iY - 1];
    }
    return tResult;
}

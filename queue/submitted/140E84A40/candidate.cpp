extern "C" int abs(int);
#pragma intrinsic(abs)
struct Vec3_140E84A40
{
    float x, y, z;
    __forceinline Vec3_140E84A40() {}
    __forceinline Vec3_140E84A40(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    __forceinline const float& operator[](unsigned int i) const { return (&x)[i]; }
};
void sub_0000000140E84610(int* pAxes, int nFrom, int nTo, bool bKeepSign);   // 0x0000000140E84610

struct Signs_140E84A40 { signed char a[2]; };
struct Places_140E84A40 { unsigned char a[2]; };
extern const Signs_140E84A40 g_00000001415E6948[];   // 0x00000001415E6948
extern const Places_140E84A40 g_00000001415E6920[];   // 0x00000001415E6920

// Converts a vector between two of the axis conventions: the first four share x and only map y and z through the
// tables; the others go through the general axis map.
// 0x0000000140E84A40
Vec3_140E84A40 sub_0000000140E84A40(int nFrom, int nTo, const Vec3_140E84A40& v, bool bKeepSign)
{
    if (nFrom == nTo)
        return v;
    if (nFrom < 4 && nTo < 4)
    {
        const int k = nTo + nFrom * 4;
        const float fY = (g_00000001415E6948[k].a[0] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        const float fZ = (g_00000001415E6948[k].a[1] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        return Vec3_140E84A40(v.x, fY * v[g_00000001415E6920[k].a[0]], fZ * v[g_00000001415E6920[k].a[1]]);
    }
    int aAxes[3];
    sub_0000000140E84610(aAxes, nFrom, nTo, bKeepSign);
    const int aPlace[3] = {abs(aAxes[0]), abs(aAxes[1]), abs(aAxes[2])};
    const int aSign[3] = {aAxes[0] < 0 ? -1 : 1, aAxes[1] < 0 ? -1 : 1, aAxes[2] < 0 ? -1 : 1};
    return Vec3_140E84A40((float)aSign[0] * v[aPlace[0] - 1], (float)aSign[1] * v[aPlace[1] - 1], (float)aSign[2] * v[aPlace[2] - 1]);
}

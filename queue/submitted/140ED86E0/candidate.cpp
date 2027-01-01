extern "C" int abs(int);
#pragma intrinsic(abs)
template <class T, int N> struct Array_140E84610
{
    T a[N];
    __forceinline const T& operator[](unsigned long long i) const { return a[i]; }
};
typedef Array_140E84610<Array_140E84610<signed char, 2>, 16> Signs_140E84610;
typedef Array_140E84610<Array_140E84610<unsigned char, 2>, 16> Places_140E84610;
typedef Array_140E84610<Array_140E84610<int, 3>, 16> Conventions_140E84610;   // the count is not known
struct Axes_140E84610
{
    int a[3];                               // 1-based source axis per output axis, negative to flip it
    __forceinline Axes_140E84610() {}
    __forceinline Axes_140E84610(int nX, int nY, int nZ) { a[0] = nX; a[1] = nY; a[2] = nZ; }
    __forceinline int& operator[](unsigned int i) { return a[i]; }
};
extern const Signs_140E84610 g_00000001415E6948;    // 0x00000001415E6948
extern const Places_140E84610 g_00000001415E6920;   // 0x00000001415E6920
extern Conventions_140E84610 g_0000000141C37830;    // 0x0000000141C37830
// iblis: differs its other users read one number of a row; this function reads whole rows through an array class, which decides how the row address is formed
// The two bodies are written here because the last function goes by the registers they leave alone.
// Which axis goes where between two axis conventions. The first four share x, so tables give y and z; the others come
// from each convention's own axes.
// 0x0000000140E84610
static __declspec(noinline) Axes_140E84610 sub_0000000140E84610(int nFrom, int nTo, bool bKeepSign)
{
    if (nFrom < 4 && nTo < 4)
    {
        const int k = nTo + nFrom * 4;
        const signed char* pSign = &g_00000001415E6948[k][0];
        const unsigned char* pPlace = &g_00000001415E6920[k][0];
        return Axes_140E84610(1, (pPlace[0] + 1) * pSign[0], (pPlace[1] + 1) * pSign[1]);
    }
    Axes_140E84610 tResult;
    const Array_140E84610<int, 3>& tFrom = g_0000000141C37830[nFrom];
    const Array_140E84610<int, 3>& tTo = g_0000000141C37830[nTo];
    int aPlace[3];
    for (int i = 0; i < 3; ++i)
        aPlace[i] = abs(tTo[i]);
    for (int i = 0; i < 3; ++i)
        aPlace[i] -= 1;
    if (bKeepSign)
    {
        for (int i = 0; i < 3; ++i)
        {
            const int nAxis = tFrom[i];
            tResult[aPlace[i]] = abs(nAxis);
        }
    }
    else
    {
        const int aSign[3] = {tTo[0] < 0 ? -1 : 1, tTo[1] < 0 ? -1 : 1, tTo[2] < 0 ? -1 : 1};
        for (int i = 0; i < 3; ++i)
            tResult[aPlace[i]] = aSign[i] * tFrom[i];
    }
    return tResult;
}
// A vector kept as an array: the last function's stack check shows that it is one.
struct Vec3_140E84A40
{
    float a[3];

    __forceinline Vec3_140E84A40() {}
    __forceinline Vec3_140E84A40(float fX, float fY, float fZ) { a[0] = fX; a[1] = fY; a[2] = fZ; }
    __forceinline const float& operator[](unsigned int i) const { return a[i]; }
};

// Converts a vector between two of the axis conventions: the first four share x and only map y and z through the
// tables; the others go through the general axis map.
// 0x0000000140E84A40
static __declspec(noinline) Vec3_140E84A40 sub_0000000140E84A40(int nFrom, int nTo, const Vec3_140E84A40& v, bool bKeepSign)
{
    if (nFrom == nTo)
        return v;
    if (nFrom < 4 && nTo < 4)
    {
        const int k = nTo + nFrom * 4;
        const float fY = (g_00000001415E6948[k][0] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        const float fZ = (g_00000001415E6948[k][1] < 0 && !bKeepSign) ? -1.0f : 1.0f;
        return Vec3_140E84A40(v[0], fY * v[g_00000001415E6920[k][0]], fZ * v[g_00000001415E6920[k][1]]);
    }
    Axes_140E84610 aAxes = sub_0000000140E84610(nFrom, nTo, bKeepSign);
    const int aPlace[3] = {abs(aAxes[0]), abs(aAxes[1]), abs(aAxes[2])};
    const int aSign[3] = {aAxes[0] < 0 ? -1 : 1, aAxes[1] < 0 ? -1 : 1, aAxes[2] < 0 ? -1 : 1};
    return Vec3_140E84A40((float)aSign[0] * v[aPlace[0] - 1], (float)aSign[1] * v[aPlace[1] - 1], (float)aSign[2] * v[aPlace[2] - 1]);
}
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC

struct Vec4_140ED86E0
{
    union
    {
        float a[4];
        struct
        {
            Vec3_140E84A40 tVector;
            float fW;
        };
    };

    __forceinline Vec4_140ED86E0(const Vec3_140E84A40& v, float w) { a[0] = v[0]; a[1] = v[1]; a[2] = v[2]; a[3] = w; }
};

// Converts a vector with a fourth number from the first axis convention to the current one: kind 1 with its signs,
// kind 2 without them; anything else stays as it is, and the fourth number always does.
// 0x0000000140ED86E0
Vec4_140ED86E0 sub_0000000140ED86E0(const Vec4_140ED86E0& v, int nKind)
{
    if (nKind == 1)
        return Vec4_140ED86E0(sub_0000000140E84A40(0, g_0000000141E75CBC, v.tVector, false), v.a[3]);
    if (nKind == 2)
        return Vec4_140ED86E0(sub_0000000140E84A40(0, g_0000000141E75CBC, v.tVector, true), v.a[3]);
    return v;
}

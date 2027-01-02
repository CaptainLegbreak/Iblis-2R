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
    __forceinline const int& operator[](unsigned int i) const { return a[i]; }
};
extern const Signs_140E84610 g_00000001415E6948;    // 0x00000001415E6948
extern const Places_140E84610 g_00000001415E6920;   // 0x00000001415E6920
extern Conventions_140E84610 g_0000000141C37830;    // 0x0000000141C37830
// iblis: differs its other users read one number of a row; this function reads whole rows through an array class, which decides how the row address is formed
// The body is written here because the last function goes by the registers it leaves alone.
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
// A vector kept as an array.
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

// A rotation between two axis conventions: the imaginary part is mapped like a vector, and the real part changes its sign
// when the two conventions differ in handedness.
struct Vec3_140E84BD0 { float x, y, z; };
struct Quat_140E84BD0
{
    float a[4];

    __forceinline Quat_140E84BD0(const Vec3_140E84BD0& t, float f) { *reinterpret_cast<Vec3_140E84BD0*>(a) = t; a[3] = f; }
    __forceinline const float& operator[](unsigned int i) const { return a[i]; }
};
__forceinline Vec3_140E84BD0 MakeVec3_140E84BD0(float x, float y, float z)
{
    Vec3_140E84BD0 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
extern char g_0000000141C34DD8[];   // 0x0000000141C34DD8
__forceinline float Handedness_140E84BD0(int nFrom, int nTo)
{
    return g_0000000141C34DD8[nTo] != g_0000000141C34DD8[nFrom] ? -1.0f : 1.0f;
}
// One number in a class of its own: the product then takes the value first, as the game does.
struct Scalar_140E84BD0
{
    float f;

    __forceinline Scalar_140E84BD0(float v) : f(v) {}
    __forceinline Scalar_140E84BD0 operator*(const Scalar_140E84BD0& o) const { return Scalar_140E84BD0(f * o.f); }
};

// 0x0000000140E84BD0
static __declspec(noinline) Quat_140E84BD0 sub_0000000140E84BD0(int nFrom, int nTo, const Quat_140E84BD0& q)
{
    if (nFrom == nTo)
        return q;
    if (nFrom < 4 && nTo < 4)
    {
        const int k = nTo + nFrom * 4;
        const float fY = g_00000001415E6948[k][0] < 0 ? -1.0f : 1.0f;
        const float fZ = g_00000001415E6948[k][1] < 0 ? -1.0f : 1.0f;
        const Array_140E84610<unsigned char, 2>& tPlaces = g_00000001415E6920[k];
        const float w = (Scalar_140E84BD0(q[3]) * Scalar_140E84BD0(Handedness_140E84BD0(nFrom, nTo))).f;
        return Quat_140E84BD0(MakeVec3_140E84BD0(q[0], fY * q[tPlaces[0]], fZ * q[tPlaces[1]]), w);
    }
    Axes_140E84610 aAxes = sub_0000000140E84610(nFrom, nTo, false);
    int aPlace[3];
    for (int i = 0; i < 3; ++i)
        aPlace[i] = abs(aAxes[i]);
    for (int i = 0; i < 3; ++i)
        aPlace[i] -= 1;
    const float w = (Scalar_140E84BD0(q[3]) * Scalar_140E84BD0(Handedness_140E84BD0(nFrom, nTo))).f;
    const int aSign[3] = {aAxes[0] < 0 ? -1 : 1, aAxes[1] < 0 ? -1 : 1, aAxes[2] < 0 ? -1 : 1};
    return Quat_140E84BD0(MakeVec3_140E84BD0((float)aSign[0] * q[aPlace[0]], (float)aSign[1] * q[aPlace[1]], (float)aSign[2] * q[aPlace[2]]), w);
}

extern "C" float __cdecl sinf(float);
extern "C" float __cdecl cosf(float);
#pragma intrinsic(sinf, cosf)
struct Quat_140E85B40
{
    float a[4];
    __forceinline Quat_140E85B40() {}
    __forceinline Quat_140E85B40(float fX, float fY, float fZ, float fW) { a[0] = fX; a[1] = fY; a[2] = fZ; a[3] = fW; }
    __forceinline float& operator[](unsigned int i) { return a[i]; }
    Quat_140E85B40 sub_0000000140E85B40() const;   // 0x0000000140E85B40
    Quat_140E85B40& sub2_0000000140E85B40(Quat_140E85B40& tResult) const;   // 0x0000000140E85B40
};
__forceinline Vec3_140E84A40 Times(const Vec3_140E84A40& v, float f) { return Vec3_140E84A40(v[0] * f, v[1] * f, v[2] * f); }
__forceinline Vec3_140E84A40 Half(const Vec3_140E84A40& t, int n) { return Times(sub_0000000140E84A40(n, 0, t, false), 0.5f); }
__forceinline Vec3_140E84A40 Half2(const Vec3_140E84A40& t, int n) { const Vec3_140E84A40 v = sub_0000000140E84A40(n, 0, t, false); return Vec3_140E84A40(v[0] * 0.5f, v[1] * 0.5f, v[2] * 0.5f); }
__forceinline Quat_140E85B40 FromEuler(const Vec3_140E84A40& t)
{
    const float fX = t[0], fY = t[1], fZ = t[2];
    const float fSinX = sinf(fX);
    const float fCosX = cosf(fX);
    const float fSinY = sinf(fY);
    const float fCosY = cosf(fY);
    const float fSinZ = sinf(fZ);
    const float fCosZ = cosf(fZ);
    const float cc = fCosZ * fCosY; const float sc = fSinZ * fCosY; const float ss = fSinZ * fSinY; const float cs = fCosZ * fSinY;const float w1 = ss * fSinX; const float w2 = cc * fCosX;  Quat_140E85B40 r; r.a[0] = cc * fSinX - ss * fCosX; r.a[3] = w1 + w2; r.a[1] = cs * fCosX + sc * fSinX; r.a[2] = sc * fCosX - cs * fSinX; return r;
}
// 0x0000000140E859A0
Quat_140E84BD0 sub_0000000140E859A0(const Vec3_140E84A40& t, int n)
{
    const Vec3_140E84A40 h = Half(t, n); const Quat_140E85B40 u = FromEuler(h).sub_0000000140E85B40(); return sub_0000000140E84BD0(0, n, *(const Quat_140E84BD0*)&u);
}

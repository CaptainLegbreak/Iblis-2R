union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);
union __declspec(intrin_type) __declspec(align(16)) __m128d { double m128d_f64[2]; };
extern "C" __m128d _mm_load_sd(const double* p);
extern "C" __m128 _mm_castpd_ps(__m128d t);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_movelh_ps(__m128 a, __m128 b);

struct Vec3_1409B8590
{
    float a[3];

    Vec3_1409B8590() {}
    Vec3_1409B8590(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3_1409B8590 operator-() const { return Vec3_1409B8590(-a[0], -a[1], -a[2]); }
    Vec3_1409B8590 operator*(float f) const { return Vec3_1409B8590(a[0] * f, a[1] * f, a[2] * f); }
    float Length() const { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]))); }
    Vec3_1409B8590 Normalized() const { return *this * (1.0f / Length()); }
};

inline Vec3_1409B8590 Cross_1409B8590(const Vec3_1409B8590& l, const Vec3_1409B8590& r)
{
    return Vec3_1409B8590(l.a[1] * r.a[2] - l.a[2] * r.a[1], l.a[2] * r.a[0] - l.a[0] * r.a[2], l.a[0] * r.a[1] - l.a[1] * r.a[0]);
}

inline __m128 Load_1409B8590(const Vec3_1409B8590* p)
{
    __m128 tXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(p)));
    __m128 tZ = _mm_load_ss(&p->a[2]);
    return _mm_movelh_ps(tXY, tZ);
}

struct Matrix_1409B8590
{
    __m128 aRow[4];
};

extern const Vec3_1409B8590 g_000000014165DB20;   // 0x000000014165DB20
extern const __m128 g_000000014165DB10;   // 0x000000014165DB10

struct Object_1409B8590
{
    Matrix_1409B8590 sub_00000001409B8590(const Vec3_1409B8590& tDirection);
};

// Builds a rotation whose second row points against the direction: the first row is the side axis (a fixed axis
// when the direction is near vertical), the third the up axis, the fourth the identity row.
// 0x00000001409B8590
Matrix_1409B8590 Object_1409B8590::sub_00000001409B8590(const Vec3_1409B8590& tDirection)
{
    Vec3_1409B8590 tForward = -tDirection.Normalized();
    Vec3_1409B8590 tFlat(tForward.a[0], 0.0f, tForward.a[2]);
    Vec3_1409B8590 tSide = tFlat.Length() < 1e-5 ? g_000000014165DB20 : Cross_1409B8590(tForward, tFlat).Normalized();
    Vec3_1409B8590 tUp = Cross_1409B8590(tSide, tForward).Normalized();
    Matrix_1409B8590 tResult;
    tResult.aRow[0] = Load_1409B8590(&tSide);
    tResult.aRow[1] = Load_1409B8590(&tForward);
    tResult.aRow[2] = Load_1409B8590(&tUp);
    tResult.aRow[3] = g_000000014165DB10;
    return tResult;
}

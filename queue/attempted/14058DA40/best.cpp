 
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector2_14058DA40
{
    float x, y;                             // 0x00
};
struct Vector3_14058DA40
{
    float x, y, z;                          // 0x00

     
};
struct Point_14058DA40
{
    int x, y;                               // 0x00
};
// Four numbers for the vector unit.
struct Vector4_14058DA40
{
    __m128 v;                               // 0x00
};
struct Settings_1404D6780;
Settings_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct View_14058DA40;
struct ViewSettings_14058DA40
{
    char a00[0x18];
    View_14058DA40* pView;                  // 0x18
};
struct Place_14058DA40 : Vector3_14058DA40
{
};
struct Place2_14058DA40
{
    Vector3_14058DA40 t;
    operator const Vector3_14058DA40&() const { return t; }
};
struct View_14058DA40
{
    Vector3_14058DA40 sub_00000001404BC7C0(Vector2_14058DA40 tAt, void* p4, bool b5);   // 0x00000001404BC7C0
};
void sub_0000000140080130(int* pX, int* pY);   // 0x0000000140080130
extern int g_0000000141999C28;   // 0x0000000141999C28
extern int g_0000000141999C2C;   // 0x0000000141999C2C

inline __m128 Load(const Vector3_14058DA40 t)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&t)), _mm_load_ss(&t.z));
}
inline float Sum(__m128 v)
{
    v = _mm_add_ps(v, _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)));
    v = _mm_add_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 3, 2)), v);
    return _mm_cvtss_f32(v);
}
inline __m128 Scale(__m128 v, float f) { return _mm_mul_ps(_mm_set1_ps(f), v); }
inline float Dot(__m128 a, __m128 b) { return Sum(_mm_mul_ps(a, b)); }
inline Vector3_14058DA40 Store(__m128 v)
{
    const Vector3_14058DA40 t = { _mm_cvtss_f32(v), _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))), _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))) };
    return t;
}

extern const __m128 g_0000000141575230;   // 0x0000000141575230
extern const __m128 g_000000014164BF70;   // 0x000000014164BF70

struct Picker_14058DA40
{
    Vector3_14058DA40 sub_000000014058DA40(const Point_14058DA40& tPoint);   // 0x000000014058DA40
};

inline Vector2_14058DA40 ToScreen(const Point_14058DA40& tPoint)
{
    Point_14058DA40 tCopy;
    tCopy.x = tPoint.x;
    tCopy.y = tPoint.y;
    Vector2_14058DA40 tAt;
    if (g_0000000141999C2C && g_0000000141999C28)
    {
        const Vector2_14058DA40 t = { (float)tCopy.x * (1.0f / 65536.0f), (float)tCopy.y * (1.0f / 65536.0f) };
        tAt = t;
    }
    else
    {
        sub_0000000140080130(&tCopy.x, &tCopy.y);
        const Vector2_14058DA40 t = { (float)tCopy.x, (float)tCopy.y };
        tAt = t;
    }
    return tAt;
}
inline Vector3_14058DA40 Drop2(__m128 v)
{
    const float f = Dot(Scale(g_0000000141575230, 0.6f), g_000000014164BF70) * 4.0f;
    return Store(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(f), g_000000014164BF70), v));
}

inline Vector3_14058DA40 OnGround(const Point_14058DA40& tPoint)
{
    return ((ViewSettings_14058DA40*)sub_00000001404D6780())->pView->sub_00000001404BC7C0(ToScreen(tPoint), nullptr, true);
}
// The place on the ground under a point of the screen, moved along the view's direction.
// 0x000000014058DA40
Vector3_14058DA40 Picker_14058DA40::sub_000000014058DA40(const Point_14058DA40& tPoint)
{
    const __m128 vNear = Load(OnGround(tPoint));
    const float f = Sum(_mm_mul_ps(_mm_mul_ps(_mm_set1_ps(0.6f), g_0000000141575230), g_000000014164BF70)) * 4.0f;
    return Store(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(f), g_000000014164BF70), vNear));
}

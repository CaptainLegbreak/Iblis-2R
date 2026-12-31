#include <xmmintrin.h>
struct Vector4
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
    float fW;   // 0x0C
};
inline float MinFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
inline float MaxFloat(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
// The two bodies are written here because the function below goes by the registers they leave alone. Their sources are
// the ones already matched.
// 0x0000000140ED8840
static __declspec(noinline) Vector4 sub_0000000140ED8840(const Vector4& a, const Vector4& b)
{
    Vector4 tResult;
    tResult.fX = MinFloat(a.fX, b.fX);
    tResult.fY = MinFloat(a.fY, b.fY);
    tResult.fZ = MinFloat(a.fZ, b.fZ);
    tResult.fW = MinFloat(a.fW, b.fW);
    return tResult;
}
// 0x0000000140ED8890
static __declspec(noinline) Vector4 sub_0000000140ED8890(const Vector4& a, const Vector4& b)
{
    Vector4 tResult;
    tResult.fX = MaxFloat(a.fX, b.fX);
    tResult.fY = MaxFloat(a.fY, b.fY);
    tResult.fZ = MaxFloat(a.fZ, b.fZ);
    tResult.fW = MaxFloat(a.fW, b.fW);
    return tResult;
}
__forceinline float Saturate(float f)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_max_ss(_mm_setzero_ps(), _mm_set_ss(f))));
}
__forceinline __m128 Load(const Vector4& v) { return _mm_loadu_ps(&v.fX); }
__forceinline __m128 Mix(__m128 vFrom, __m128 vDelta, float f) { return _mm_add_ps(_mm_mul_ps(_mm_set1_ps(f), vDelta), vFrom); }
__forceinline Vector4 Store(__m128 v) { Vector4 t; _mm_storeu_ps(&t.fX, v); return t; }
__forceinline void Get(Vector4& t, const Vector4& v) { t = v; }
__forceinline void Low(Vector4* p, const Vector4& a, const Vector4& b) { *p = sub_0000000140ED8840(a, b); }
__forceinline void High(Vector4* p, const Vector4& a, const Vector4& b) { *p = sub_0000000140ED8890(a, b); }
__forceinline void Both(Vector4* pMin, Vector4* pMax, const Vector4& a, const Vector4& b) { *pMin = sub_0000000140ED8840(a, b); *pMax = sub_0000000140ED8890(a, b); }
struct Wrap : Vector4 { __forceinline Wrap(const __m128 v) { _mm_storeu_ps(&fX, v); } };
__forceinline void Copy(Vector4* p, const Vector4& v) { _mm_storeu_ps(&p->fX, _mm_loadu_ps(&v.fX)); }
__forceinline void Put(Vector4& t, const __m128 v) { _mm_storeu_ps(&t.fX, v); }
__forceinline Vector4& MinTo(Vector4& r, const Vector4& a, const Vector4& b) { return r = sub_0000000140ED8840(a, b); }
__forceinline Vector4& MaxTo(Vector4& r, const Vector4& a, const Vector4& b) { return r = sub_0000000140ED8890(a, b); }
__forceinline void Set(Vector4& r, const Vector4 v) { r = v; }
__forceinline void SetV(Vector4& r, const Vector4& v) { r = v; }
__forceinline void SetP(Vector4* r, const Vector4* v) { *r = *v; }
__forceinline void SetM(Vector4* r, const Vector4& v) { _mm_storeu_ps(&r->fX, _mm_loadu_ps(&v.fX)); }
__forceinline Vector4 Make(const __m128 v) { Vector4 t; _mm_storeu_ps(&t.fX, v); return t; }
__forceinline const Vector4* Addr(const Vector4& v) { return &v; }
__forceinline void Two(Vector4* pMin, Vector4* pMax, const Vector4 a, const Vector4 b) { *pMin = sub_0000000140ED8840(a, b); *pMax = sub_0000000140ED8890(a, b); }

struct V : Vector4 { __forceinline V(const __m128 v) { _mm_storeu_ps(&fX, v); } };
__forceinline void Two2(Vector4* pMin, Vector4* pMax, const V a, const V b) { *pMin = sub_0000000140ED8840(a, b); *pMax = sub_0000000140ED8890(a, b); }
__forceinline void Two3(Vector4* pMin, Vector4* pMax, const __m128 va, const __m128 vb) { Vector4 a, b; Put(a, va); Put(b, vb); *pMin = sub_0000000140ED8840(a, b); *pMax = sub_0000000140ED8890(a, b); }
__forceinline void Two4(Vector4* pMin, Vector4* pMax, const Vector4& a, const Vector4& b) { *pMin = sub_0000000140ED8840(a, b); *pMax = sub_0000000140ED8890(a, b); }
__forceinline Vector4 Min2(const Vector4 a, const Vector4 b) { return sub_0000000140ED8840(a, b); }
// The smallest and largest corner between two points on the way from one vector to another.
// 0x0000000140FC0FA0
void sub_0000000140FC0FA0(const Vector4& tFrom, const Vector4& tTo, float fStart, float fEnd, Vector4* pMin, Vector4* pMax)
{
    const float s = Saturate(fStart); const float e = Saturate(fEnd); const __m128 vFrom = Load(tFrom); const __m128 vDelta = _mm_sub_ps(Load(tTo), vFrom); Two3(pMin, pMax, Mix(vFrom, vDelta, s), Mix(vFrom, vDelta, e));
}

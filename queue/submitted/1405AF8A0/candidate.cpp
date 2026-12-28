// Runs a queued change of the light's direction: turns the direction it has into a new one, scaled by the settings'
// strength, and moves the light on by the time that was captured.
#include <emmintrin.h>
struct Vec3_140928670
{
    float x, y, z;
};
inline Vec3_140928670 operator*(const Vec3_140928670& v, float f)
{
    Vec3_140928670 r;
    r.x = v.x * f;
    r.y = v.y * f;
    r.z = v.z * f;
    return r;
}
// DirectXMath's XMLoadFloat3.
inline __m128 Load(const Vec3_140928670& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v)));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
struct Vec4_1405AF8A0
{
    __m128 v;

    Vec4_1405AF8A0() {}
    Vec4_1405AF8A0(__m128 t) : v(t) {}
    explicit Vec4_1405AF8A0(const Vec3_140928670& t) : v(Load(t)) {}
    Vec3_140928670 ToVec3() const
    {
        Vec3_140928670 r = { _mm_cvtss_f32(v), _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55)), _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xAA)) };
        return r;
    }
};
struct Scene_1405AF8A0
{
    char pad000[0x320];
    __m128 vDirection;                      // 0x320
    void SetDirection(Vec3_140928670 t) { _mm_storeu_ps((float*)&vDirection, Load(t)); }
};
struct Light_1405AF8A0
{
    Scene_1405AF8A0* pScene;                // 0x00
    char pad08[0xA8];
    __m128 vDirection;                      // 0xB0
};
struct Settings_1405AF8A0
{
    char pad0000[0x1730];
    float fStrength;                        // 0x1730
};
struct Owner_1405AF8A0
{
    char pad00[0xB8];
    Light_1405AF8A0* pLight;                // 0xB8
};
void sub_0000000140875340(Vec3_140928670 tVector, Vec3_140928670* pDirection, float* pLength);   // 0x0000000140875340
// iblis: differs a 12-byte vector passed by value reaches the callee as a pointer to a copy, which is how it is written there
void sub_00000001405D4C30(Light_1405AF8A0* pLight, float fTime);   // 0x00000001405D4C30

inline Vec3_140928670 Split(const Vec3_140928670& t, float* f) { Vec3_140928670 r; sub_0000000140875340(t, &r, f); return r; }
struct Change_1405AF8A0
{
    Settings_1405AF8A0* pSettings;          // 0x00
    Owner_1405AF8A0* pOwner;                // 0x08
    float fTime;                            // 0x10

    bool operator()() const
    {
        float fLength;
        const Vec3_140928670 tDirection = Split(Vec4_1405AF8A0(pOwner->pLight->vDirection).ToVec3(), &fLength);
        pOwner->pLight->pScene->SetDirection(tDirection * (fLength * pSettings->fStrength));
        sub_00000001405D4C30(pOwner->pLight, fTime);
        return true;
    }
};
struct Impl_1405AF8A0
{
    void* pVtbl;                            // 0x00
    Change_1405AF8A0 tChange;               // 0x08
};

// 0x00000001405AF8A0
bool sub_00000001405AF8A0(const Impl_1405AF8A0* pThis)
{
    Change_1405AF8A0 t = pThis->tChange;
    return t();
}

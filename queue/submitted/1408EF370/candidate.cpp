// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

// The visit's body, which the link saw.
#include <emmintrin.h>
struct Row_1408F0B60 { float m[4]; };
struct Matrix_1408F0B60 { Row_1408F0B60 a, b, c, d; };
struct Float3_1408F0B60 { float x, y, z; };
struct Vector_1408F0B60
{
    __m128 v;
};
struct Light_1408F0B60
{
    float aColor[4];                    // 0x00
    char pad10[8];
    float fIntensity;                   // 0x18
    int nShadowMap;                     // 0x1C
    Float3_1408F0B60 tAmbient;          // 0x20
    char pad2C[4];
    unsigned int nShadowId;             // 0x30
    char pad34[0xC];
    float f40;                          // 0x40
    float f44;                          // 0x44
};
struct Transform_1408F0B60
{
    float aLocal[16];                   // 0x00
    float aWorld[16];                   // 0x40
};
struct Pack_1408F0B60
{
    Transform_1408F0B60* pTransform;    // 0x00
    Light_1408F0B60* pLight;            // 0x08
};
struct Constants_1408F0B60
{
    char pad000[0x154];
    float f154;                         // 0x154
    Float3_1408F0B60 tColor;            // 0x158
    Float3_1408F0B60 tAmbient;          // 0x164
    float f170;                         // 0x170
    float fIntensity;                   // 0x174
    char pad178[0x1D0 - 0x178];
    float aWorldToLight[16];            // 0x1D0
};
struct View_1408F0B60
{
    char pad00[0x4C];
    float f4C;                          // 0x4C
};
struct Registry_1405351B0;
Matrix_1408F0B60 sub_00000001408EAE20(const float* pWorld, float fValue);   // 0x00000001408EAE20
unsigned long long sub_00000001405353A0(Registry_1405351B0* pRegistry, unsigned int nId);   // 0x00000001405353A0
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Visit_1408F0B60
{
    bool* pbFound;                      // 0x00
    Constants_1408F0B60* pConstants;    // 0x08
    View_1408F0B60** ppView;            // 0x10
    Registry_1405351B0** ppRegistry;    // 0x18

    __declspec(noinline) void Light(const Pack_1408F0B60& tPack) const;
};
// The first three parts of a vector, each times f.
inline Float3_1408F0B60 Scale_1408F0B60(__m128 v, float f)
{
    const __m128 n = _mm_set_ss(f);
    Float3_1408F0B60 r;
    _mm_store_ss(&r.x, _mm_mul_ss(n, v));
    _mm_store_ss(&r.y, _mm_mul_ss(n, _mm_shuffle_ps(v, v, 0x55)));
    _mm_store_ss(&r.z, _mm_mul_ss(n, _mm_shuffle_ps(v, v, 0xAA)));
    return r;
}

// Fills the light part of the constants from the first directional light; a second one gives up its shadow and is reported.
// 0x00000001408F0B60
void Visit_1408F0B60::Light(const Pack_1408F0B60& tPack) const
{
    Transform_1408F0B60& tTransform = *tPack.pTransform;
    Light_1408F0B60& tLight = *tPack.pLight;
    if (!*pbFound)
    {
        *pbFound = tLight.fIntensity > 0.0f;
        pConstants->fIntensity = tLight.fIntensity;
        *(Matrix_1408F0B60*)pConstants->aWorldToLight = sub_00000001408EAE20(tTransform.aWorld, (*ppView)->f4C);
        pConstants->f154 = tLight.f40;
        const Vector_1408F0B60 v = *(const Vector_1408F0B60*)tLight.aColor;
        pConstants->tColor = Scale_1408F0B60(v.v, tLight.fIntensity);
        pConstants->tAmbient = tLight.tAmbient;
        pConstants->f170 = tLight.f44;
    }
    else
    {
        const unsigned int nId = tLight.nShadowId;
        Registry_1405351B0* const pReg = *ppRegistry;
        tLight.nShadowMap = -1;
        sub_00000001405353A0(pReg, nId);
        sub_0000000140B57020("DirectLightShadows", 4, "<>", 0, "More than one directional light has been enabled to cast shadows, casting will be disabled for the additional directional lights");
    }
}

struct First_1408EF370
{
    int a00[0x18];
};
struct Second_1408EF370
{
    int a00[0x34];
};
struct Third_1408EF370 {};

struct Visit_1408EF370
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10
    void* p18;                                 // 0x18

    void operator()(First_1408EF370& tFirst, Second_1408EF370& tSecond) const;
};

namespace std
{
inline void apply(Visit_1408EF370& tVisit, std::tuple<First_1408EF370&, Second_1408EF370&>&& tPack)
{
    reinterpret_cast<const Visit_1408F0B60&>(tVisit).Light((const Pack_1408F0B60&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001408EF370
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408EF370, Second_1408EF370, Third_1408EF370>::each(Visit_1408EF370) const;

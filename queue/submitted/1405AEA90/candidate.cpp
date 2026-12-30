// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component, and calls the functor with the components.
#include <cstdint>
namespace entt { enum class entity : std::uint32_t; }
#include "intrin.h"
#include <xmmintrin.h>
namespace dbg_14046D1F0 {
struct Object_14046D1F0;
struct Object_14046D1F0
{
    __m128 n00;                         // 0x00
};

static __forceinline float bcGetY(Object_14046D1F0* pArg1)
{
    float fLocal1;
    _mm_store_ss(&fLocal1, _mm_shuffle_ps(pArg1->n00, pArg1->n00, 85));
    return fLocal1;
}

}
namespace dbg_1406EA8B0 {
struct Object_1406EA8B0;
struct Object_1406EA8B0
{
    __m128 n00;                         // 0x00
};

static __forceinline float bcGetX(Object_1406EA8B0* pArg1)
{
    float fLocal1;
    _mm_store_ss(&fLocal1, pArg1->n00);
    return fLocal1;
}

}
namespace dbg_1406EA8E0 {
struct Object_1406EA8E0;
struct Object_1406EA8E0
{
    __m128 n00;                         // 0x00
};

static __forceinline float bcGetZ(Object_1406EA8E0* pArg1)
{
    float fLocal1;
    _mm_store_ss(&fLocal1, _mm_shuffle_ps(pArg1->n00, pArg1->n00, 170));
    return fLocal1;
}

}
namespace dbg_1408A7690 {
struct alignas(16) Vector_1408A7690
{
    Vector_1408A7690() = default;
    Vector_1408A7690(int);
    float x, y, z, w;
};
static __forceinline __m128 bcVecSet(float fArg1, float fArg2, float fArg3, float fArg4)
{
    Vector_1408A7690 vResult;
    vResult.x = fArg1;
    vResult.y = fArg2;
    vResult.z = fArg3;
    vResult.w = fArg4;
    return *(__m128*)&vResult;
}

}
namespace dbg_1418037B0 {
struct Object_1418037B0;
struct Object_1418037B0
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcNormalize4(Object_1418037B0* v)
{
    __m128 t = _mm_mul_ps(v->n00, v->n00);
    __m128 u = _mm_shuffle_ps(t, t, 177);
    t = _mm_add_ps(t, u);
    u = _mm_shuffle_ps(t, t, 78);
    t = _mm_add_ps(t, u);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    t = _mm_shuffle_ps(t, t, 0);
    return _mm_mul_ps(t, v->n00);
}

}
struct bcMtx44;
struct bcMtx44
{
    __m128 n00;                             // 0x00
    __m128 n10;                             // 0x10
    __m128 n20;                             // 0x20
};

static __forceinline float bcGetY(void* a0) { return dbg_14046D1F0::bcGetY((dbg_14046D1F0::Object_14046D1F0*)a0); }
static __forceinline float bcGetX(void* a0) { return dbg_1406EA8B0::bcGetX((dbg_1406EA8B0::Object_1406EA8B0*)a0); }
static __forceinline float bcGetZ(void* a0) { return dbg_1406EA8E0::bcGetZ((dbg_1406EA8E0::Object_1406EA8E0*)a0); }
static __forceinline __m128 bcVecSet(float a0, float a1, float a2, float a3) { auto r_ = dbg_1408A7690::bcVecSet(a0, a1, a2, a3); return *(__m128*)&r_; }
static __forceinline __m128 bcNormalize4(void* a0) { auto r_ = dbg_1418037B0::bcNormalize4((dbg_1418037B0::Object_1418037B0*)a0); return *(__m128*)&r_; }

// Defined here, static, so that its registers are known, as LTCG knew them.
// 0x0000000140B519C0
static __declspec(noinline) __m128 sub_0000000140B519C0(bcMtx44* m)
{
    __m128 nLocal1 = m->n00;
    float xx = bcGetX(&nLocal1);
    __m128 nLocal3 = m->n00;
    float xy = bcGetY(&nLocal3);
    __m128 nLocal5 = m->n00;
    float xz = bcGetZ(&nLocal5);
    __m128 nLocal7 = m->n10;
    float yx = bcGetX(&nLocal7);
    __m128 nLocal9 = m->n10;
    float yy = bcGetY(&nLocal9);
    __m128 nLocal11 = m->n10;
    float yz = bcGetZ(&nLocal11);
    __m128 nLocal13 = m->n20;
    float zx = bcGetX(&nLocal13);
    __m128 nLocal15 = m->n20;
    float zy = bcGetY(&nLocal15);
    __m128 nLocal17 = m->n20;
    float zz = bcGetZ(&nLocal17);
    float trace = xx + yy + zz + 1.0f;
    float w;
    float x;
    float y;
    float z;
    if (trace >= 1.0f)
    {
        w = trace;
        x = yz - zy;
        y = zx - xz;
        z = xy - yx;
    }
    else
    {
        if (xx > yy && xx > zz)
        {
            x = xx - yy - zz + 1.0f;
            y = yx + xy;
            z = zx + xz;
            w = yz - zy;
        }
        else
        {
            if (yy > zz)
            {
                y = yy - zz - xx + 1.0f;
                z = zy + yz;
                x = xy + yx;
                w = zx - xz;
            }
            else
            {
                z = zz - xx - yy + 1.0f;
                x = xz + zx;
                y = yz + zy;
                w = xy - yx;
            }
        }
    }
    __m128 nLocal24 = bcVecSet(x, y, z, w);
    __m128 nLocal25 = nLocal24;
    __m128 nLocal26 = bcNormalize4(&nLocal25);
    return nLocal26;
}

struct Transform_1405AE910
{
    __m128 aLocal[4];                       // 0x00
    __m128 aWorld[4];                       // 0x40
    char a80[0x50];
};
struct Emitter_1405AE910
{
    int aData[12];
};
struct Active_1405AE910 {};
extern const __m128 g_0000000141576D50;   // 0x0000000141576D50
void sub_00000001405D2790(Emitter_1405AE910* pEmitter, const __m128& vPosition, const __m128& qRotation, float fTime);   // 0x00000001405D2790

// A point moved by a matrix.
static __forceinline __m128 TransformPoint(const __m128* m, const __m128& v)
{
    __m128 r = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0]), m[3]);
    r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1]));
    return _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m[2]));
}
// Moves an emitter to its owner's place and turn.
struct Visit_1405AE910
{
    float fTime;

    __forceinline void operator()(entt::entity, Transform_1405AE910& tTransform, Emitter_1405AE910& tEmitter) const
    {
        const __m128 qRotation = sub_0000000140B519C0(reinterpret_cast<bcMtx44*>(tTransform.aWorld));
        const __m128 vPosition = TransformPoint(tTransform.aWorld, g_0000000141576D50);
        sub_00000001405D2790(&tEmitter, vPosition, qRotation, fTime);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405AEA90
template void entt::basic_view<entt::entity, entt::exclude_t<>, Transform_1405AE910, Emitter_1405AE910, const Active_1405AE910>::traverse<const Active_1405AE910, Visit_1405AE910>(Visit_1405AE910) const;

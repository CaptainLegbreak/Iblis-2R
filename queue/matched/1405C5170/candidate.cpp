// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct ComponentA_1405C5170
{
    char a00[0x70];
    __m128 vPosition;                          // 0x70
    char a80[0x50];
};
struct ComponentB_1405C5170
{
    int nId;                                   // 0x00
    float fRadius;                             // 0x04
    entt::entity nOwner;                       // 0x08
};
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

inline float LengthSquared(__m128 v)
{
    __m128 vDot = _mm_mul_ps(v, v);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_cvtss_f32(_mm_add_ss(vDot, vTemp));
}
// Finds the nearest free one of a kind that is in reach.
struct Func_1405C5170
{
    const int& nId;                            // 0x00
    const ComponentA_1405C5170& tOther;        // 0x08
    float& fNearest;                           // 0x10
    entt::entity& nFound;                      // 0x18

    void operator()(const entt::entity nEntity,  ComponentA_1405C5170& tA,  ComponentB_1405C5170& tB) const
    {
        if (!(tB.nOwner == entt::null) || tB.nId != nId)
            return;
        const __m128 vDelta = _mm_sub_ps(tA.vPosition, tOther.vPosition);
        const float fDistance = LengthSquared(vDelta);
        if (tB.fRadius * tB.fRadius > fDistance && fNearest > fDistance)
        {
            nFound = nEntity;
            fNearest = fDistance;
        }
    }
};

// 0x00000001405C5170
template void entt::basic_view<entt::entity, entt::exclude_t<>,  ComponentA_1405C5170,  ComponentB_1405C5170>::traverse< ComponentA_1405C5170, Func_1405C5170>(Func_1405C5170) const;

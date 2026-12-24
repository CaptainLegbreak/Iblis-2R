// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct ComponentA_140526370
{
    char a00[0x70];
    __m128 vPosition;                          // 0x70
    char a80[0x50];
};
struct ComponentB_140526370
{
    int nId;                                   // 0x00
    int n04;                                   // 0x04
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
// Finds the nearest one of a kind.
struct Func_140526370
{
    const int& nId;                            // 0x00
    const ComponentA_140526370& tOther;        // 0x08
    float& fNearest;                           // 0x10
    entt::entity& nFound;                      // 0x18

    void operator()(const entt::entity nEntity,  ComponentA_140526370& tA,  ComponentB_140526370& tB) const
    {
        if (tB.nId != nId)
            return;
        const __m128 vDelta = _mm_sub_ps(tOther.vPosition, tA.vPosition);
        const float fDistance = LengthSquared(vDelta);
        if (fNearest > fDistance)
        {
            nFound = nEntity;
            fNearest = fDistance;
        }
    }
};

// 0x0000000140526370
template void entt::basic_view<entt::entity, entt::exclude_t<>, ComponentA_140526370, ComponentB_140526370>::each(Func_140526370) const;

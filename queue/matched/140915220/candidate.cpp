// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

inline bool LessOrEqual(__m128 a, __m128 b)
{
    return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7;
}
struct Box_140915220
{
    __m128 vMin;                               // 0x00
    __m128 vMax;                               // 0x10

    bool Contains(__m128 v) const { return LessOrEqual(vMin, v) && LessOrEqual(v, vMax); }
};
struct Bounds_140915220
{
    char a00[0x70];
    __m128 vCenter;                            // 0x70
    char a80[0x50];
};
struct State_140915220
{
    char a00[0x1C];
    unsigned int dwFlags;                      // 0x1C
    char a20[0x68];
};
struct Tag_140915220 {};
struct ExcludeA_140915220 {};
struct ExcludeB_140915220 {};
struct ExcludeC_140915220 {};
struct ExcludeD_140915220 {};

inline void SetFlags(unsigned int& dwFlags, unsigned int nSet, unsigned int nClear)
{
    dwFlags &= ~nClear;
    dwFlags |= nSet;
}

// Marks each one as inside or outside a box.
struct Visit_140915220
{
    void* p00[2];                              // 0x00
    Box_140915220 tBox;                        // 0x10

    void operator()(const entt::entity, State_140915220& tState, Bounds_140915220& tBounds) const
    {
        if (tBox.Contains(tBounds.vCenter))
        {
            SetFlags(tState.dwFlags, 0x20, 8);
        }
        else
        {
            SetFlags(tState.dwFlags, 8, 0x20);
        }
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140915220
template void entt::basic_view<entt::entity, entt::exclude_t<ExcludeA_140915220, ExcludeB_140915220, ExcludeC_140915220, ExcludeD_140915220>, State_140915220, Bounds_140915220, Tag_140915220>::traverse<Tag_140915220, Visit_140915220>(Visit_140915220) const;

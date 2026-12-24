// iblis: std:c++17
#include <xmmintrin.h>
#include <cstdint>

namespace entt { enum class entity : std::uint32_t; }

struct First_14084B0A0 {};
struct Second_14084B0A0
{
    __m128 a00[4];                          // 0x00
    __m128 vMin;                            // 0x40
    __m128 vMax;                            // 0x50
};
struct Third_14084B0A0
{
    int a00[8];                             // 0x00
    int n20;                                // 0x20
    int a24[0x19];                          // 0x24
};
struct Without_14084B0A0 {};

struct Matrix_1408A4D90
{
    float aRows[4][4];
};
struct Vector_1408A4D90
{
    __m128 v;

    Vector_1408A4D90(const __m128& vIn) : v(vIn) {}
    Vector_1408A4D90(const Vector_1408A4D90& tOther) : v(tOther.v) {}
};
bool sub_00000001408A4D90(const Matrix_1408A4D90* pMatrix, Vector_1408A4D90 vMin, Vector_1408A4D90 vMax);   // 0x00000001408A4D90

struct Visit_14084B0A0
{
    void* p00;                              // 0x00
    const Matrix_1408A4D90* pRegion;        // 0x08
    __m128* pMin;                           // 0x10
    __m128* pMax;                           // 0x18
    bool* pbAny;                            // 0x20

    // Adds the box to the bounds when it touches the region.
    void operator()(const entt::entity nEntity, Second_14084B0A0& tBox, Third_14084B0A0& tState) const
    {
        const __m128 vMin = tBox.vMin;
        const __m128 vMax = tBox.vMax;
        if (tState.n20 == 0)
            return;
        if (!sub_00000001408A4D90(pRegion, vMin, vMax))
            return;
        *pMin = _mm_min_ps(*pMin, vMin);
        *pMax = _mm_max_ps(*pMax, vMax);
        *pbAny = true;
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Joins the bounds of every entity that has the three components and not the fourth, in the order of one pool.
// 0x000000014084B0A0
template void entt::basic_view<entt::entity, entt::exclude_t<Without_14084B0A0>, First_14084B0A0, Second_14084B0A0, Third_14084B0A0>::traverse<Third_14084B0A0, Visit_14084B0A0>(Visit_14084B0A0) const;

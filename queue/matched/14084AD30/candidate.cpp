// iblis: std:c++17
#include <xmmintrin.h>
#include <cstdint>

struct First_14084AD30 {};
struct Second_14084AD30
{
    __m128 a00[4];                          // 0x00
    __m128 vMin;                            // 0x40
    __m128 vMax;                            // 0x50
};
struct Third_14084AD30
{
    int a00[8];                             // 0x00
    int n20;                                // 0x20
    int a24[0x19];                          // 0x24
};
struct Without_14084AD30 {};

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

struct Visit_14084AD30
{
    void* p00;                              // 0x00
    const Matrix_1408A4D90* pRegion;        // 0x08
    __m128* pMin;                           // 0x10
    __m128* pMax;                           // 0x18
    bool* pbAny;                            // 0x20

    // Adds the box to the bounds when it touches the region.
    void operator()(Second_14084AD30& tBox, Third_14084AD30& tState) const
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
// 0x000000014084AD30
template void entt::basic_view<entt::entity, entt::exclude_t<Without_14084AD30>, First_14084AD30, Second_14084AD30, Third_14084AD30>::traverse<First_14084AD30, Visit_14084AD30>(Visit_14084AD30) const;

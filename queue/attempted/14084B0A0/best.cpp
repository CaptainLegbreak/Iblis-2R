// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

#include <xmmintrin.h>

struct Matrix_1408A4D90
{
    __m128 aRows[4];
};

struct __declspec(align(16)) Vector_1408A4D90
{
    float x, y, z, w;
};

// Box test against the clip volume of the matrix (min and max corners).
bool sub_00000001408A4D90(const Matrix_1408A4D90* pMatrix, Vector_1408A4D90 vMin, Vector_1408A4D90 vMax);   // 0x00000001408A4D90
struct E0_14084B0A0 {};
struct C1_14084B0A0
{
    char aPad00[0x40];
    Vector_1408A4D90 vMin;              // 0x40
    Vector_1408A4D90 vMax;              // 0x50
};
struct C2_14084B0A0
{
    char aPad00[0x20];
    int nMask;                          // 0x20
    char aPad24[0x88 - 0x24];
};


struct Visit_14084B0A0
{
    void* pUnknown00;                   // 0x00
    const Matrix_1408A4D90* pClip;      // 0x08
    Vector_1408A4D90* pMin;             // 0x10
    Vector_1408A4D90* pMax;             // 0x18
    bool* pFound;                       // 0x20

    void operator()(entt::entity, const C1_14084B0A0& t1, C2_14084B0A0& t2) const
    {
        __m128 vMin = _mm_loadu_ps(&t1.vMin.x);
        __m128 vMax = _mm_loadu_ps(&t1.vMax.x);
        if (const bool c_ = (t2.nMask == 0); c_)
            return;
        if (!sub_00000001408A4D90(pClip, t1.vMin, t1.vMax))
            return;
        _mm_storeu_ps(&pMin->x, _mm_min_ps(_mm_loadu_ps(&pMin->x), vMin));
        _mm_storeu_ps(&pMax->x, _mm_max_ps(_mm_loadu_ps(&pMax->x), vMax));
        *pFound = true;
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_14084B0A0 { int nUnused; };

// 0x000000014084B0A0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14084B0A0>, const E0_14084B0A0, const C1_14084B0A0, C2_14084B0A0>::traverse<C2_14084B0A0, Visit_14084B0A0>(Visit_14084B0A0) const;

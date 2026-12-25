// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

// The visit's body, which the link saw.
#include <emmintrin.h>

struct Matrix_1405409F0
{
    __m128 r0, r1, r2, r3;
};
struct First_1405409F0
{
    float aLocal[16];                           // 0x00
    float aWorld[16];                           // 0x40
    float aPrevious[16];                        // 0x80
    unsigned int nParent;                       // 0xC0
    char unk0xC4[0xC];

    void SetLocal(const Matrix_1405409F0& tMatrix)
    {
        *(Matrix_1405409F0*)aLocal = tMatrix;
        if ((nParent & 0xFFFFF) == 0xFFFFF)
        {
            struct Copy { float a[16]; };
            *(Copy*)aPrevious = *(const Copy*)aWorld;
            *(Matrix_1405409F0*)aWorld = tMatrix;
        }
    }
};
// A move from one place to another.
struct __declspec(align(16)) Second_1405409F0
{
    __m128 vTo;                                 // 0x00
    __m128 vFrom;                               // 0x10
    float fDuration;                            // 0x20
    float fElapsed;                             // 0x24
};
struct Pack_1405409F0
{
    Second_1405409F0* pSecond;                        // 0x00
    First_1405409F0* pFirst;                          // 0x08
    unsigned int nEntity;                       // 0x10
};
struct Registry_1407C3170;
void sub_0000000140520470(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x0000000140520470

inline float Min_1405409F0(float a, float b) { return a < b ? a : b; }

struct Visit_1405409F0
{
    float fStep;                                // 0x00
    Registry_1407C3170** ppRegistry;            // 0x08

    __declspec(noinline) void Step(const Pack_1405409F0& tPack) const;
};

// Moves an object along its way by a step; the move is taken off the object at its end.
// 0x00000001405409F0
void Visit_1405409F0::Step(const Pack_1405409F0& tPack) const
{
    Second_1405409F0& tMove = *tPack.pSecond;
    First_1405409F0& tObject = *tPack.pFirst;
    const unsigned int nEntity = tPack.nEntity;
    tMove.fElapsed += fStep;
    const float fPart = Min_1405409F0(tMove.fElapsed / tMove.fDuration, 1.0f);
    Matrix_1405409F0 tMatrix = *(const Matrix_1405409F0*)tObject.aLocal;
    tMatrix.r3 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(1.0f - fPart), tMove.vFrom), _mm_mul_ps(_mm_set1_ps(fPart), tMove.vTo));
    tObject.SetLocal(tMatrix);
    if (tMove.fElapsed >= tMove.fDuration)
        sub_0000000140520470(*ppRegistry, nEntity);
}

struct First_140526AD0
{
    int a00[0x34];
};
struct Second_140526AD0
{
    int a00[0xc];
};

struct Visit_140526AD0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140526AD0& tFirst, Second_140526AD0& tSecond) const;
};

namespace std
{
inline void apply(Visit_140526AD0& tVisit, std::tuple<entt::entity, First_140526AD0&, Second_140526AD0&>&& tPack)
{
    reinterpret_cast<const Visit_1405409F0&>(tVisit).Step((const Pack_1405409F0&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140526AD0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140526AD0, Second_140526AD0>::each(Visit_140526AD0) const;

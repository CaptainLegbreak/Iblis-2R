// iblis: std:c++17
// Tests the bounds of each listed entity against the clip volume: records whether each one is visible and grows the
// result's box by those that are.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <xmmintrin.h>

struct Matrix_1409163B0
{
    float aRows[4][4];
};

struct Vector_1409163B0
{
    __m128 v;

    Vector_1409163B0(const __m128& vIn) : v(vIn) {}
    Vector_1409163B0(const Vector_1409163B0& tOther) : v(tOther.v) {}
};

bool sub_00000001409163B0(const Matrix_1409163B0* pMatrix, Vector_1409163B0 vMin, Vector_1409163B0 vMax);   // 0x00000001409163B0

struct Bounds_1408B3A40
{
    char pad00[0x40];
    __m128 aMin;              // 0x40
    __m128 aMax;              // 0x50
};
struct Hidden_1408B3A40 { int nUnused; };

template<> entt::id_type entt::type_seq<Bounds_1408B3A40>::value() noexcept;   // 0x000000014059B830
template<> entt::id_type entt::type_seq<Hidden_1408B3A40>::value() noexcept;   // 0x00000001405B9C90

struct World_1408B3A40
{
    char pad00[0x68];
    const entt::registry* pRegistry;   // 0x68
};
void* sub_00000001406DB100();   // 0x00000001406DB100

struct Vector_1408B6C10
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(const unsigned char& nValue);   // 0x00000001408B6C10
};

struct Query_1408B3A40
{
    Matrix_1409163B0 tClip;                 // 0x00
    const entt::entity* pEntities;          // 0x40
    unsigned long long nEntities;           // 0x48
};

struct Result_1408B3A40
{
    float aMin[4];                          // 0x00
    float aMax[4];                          // 0x10
    Vector_1408B6C10 tVisible;              // 0x20
};

// 0x00000001408B3A40
bool sub_00000001408B3A40(const Query_1408B3A40* pQuery, Result_1408B3A40* pResult)
{
    const Matrix_1409163B0 tClip = pQuery->tClip;
    const auto tView = static_cast<const World_1408B3A40*>(sub_00000001406DB100())->pRegistry->view<const Bounds_1408B3A40>(entt::exclude<Hidden_1408B3A40>);
    const entt::entity* pEnd = pQuery->pEntities + pQuery->nEntities;
    for (const entt::entity* p = pQuery->pEntities; p != pEnd; ++p)
    {
        const entt::entity nEntity = *p;
        if (!tView.contains(nEntity))
            continue;
        const Bounds_1408B3A40& tBounds = tView.get<const Bounds_1408B3A40>(nEntity);
        const Vector_1409163B0 vMin = tBounds.aMin;
        const Vector_1409163B0 vMax = tBounds.aMax;
        const unsigned char bVisible = sub_00000001409163B0(&tClip, vMin, vMax);
        pResult->tVisible.PushBack(bVisible);
        if (bVisible)
        {
            __m128 vNewMin = _mm_min_ps(_mm_loadu_ps(pResult->aMin), vMin.v);
            __m128 vNewMax = _mm_max_ps(_mm_loadu_ps(pResult->aMax), vMax.v);
            _mm_storeu_ps(pResult->aMin, vNewMin);
            _mm_storeu_ps(pResult->aMax, vNewMax);
        }
    }
    return true;
}

// iblis: std:c++17
// Tests the bounds of each listed entity against the clip volume: records whether each one is visible and grows the
// result's box by those that are.
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <xmmintrin.h>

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

struct Bounds_140842640
{
    char pad00[0x40];
    __m128 aMin;              // 0x40
    __m128 aMax;              // 0x50
};
struct Hidden_140842640 { int nUnused; };

template<> entt::id_type entt::type_seq<Bounds_140842640>::value() noexcept;   // 0x000000014052CF00
template<> entt::id_type entt::type_seq<Hidden_140842640>::value() noexcept;   // 0x000000014054B1C0

struct World_140842640
{
    char pad00[0x68];
    const entt::registry* pRegistry;   // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Vector_140845790
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(const unsigned char& nValue);   // 0x0000000140845790
};

struct Query_140842640
{
    Matrix_1408A4D90 tClip;                 // 0x00
    const entt::entity* pEntities;          // 0x40
    unsigned long long nEntities;           // 0x48
};

struct Result_140842640
{
    float aMin[4];                          // 0x00
    float aMax[4];                          // 0x10
    Vector_140845790 tVisible;              // 0x20
};

// 0x0000000140842640
bool sub_0000000140842640(const Query_140842640* pQuery, Result_140842640* pResult)
{
    const Matrix_1408A4D90 tClip = pQuery->tClip;
    const auto tView = static_cast<const World_140842640*>(sub_000000014066B4D0())->pRegistry->view<const Bounds_140842640>(entt::exclude<Hidden_140842640>);
    const entt::entity* pEnd = pQuery->pEntities + pQuery->nEntities;
    for (const entt::entity* p = pQuery->pEntities; p != pEnd; ++p)
    {
        const entt::entity nEntity = *p;
        if (!tView.contains(nEntity))
            continue;
        const Bounds_140842640& tBounds = tView.get<const Bounds_140842640>(nEntity);
        const Vector_1408A4D90 vMin = tBounds.aMin;
        const Vector_1408A4D90 vMax = tBounds.aMax;
        const unsigned char bVisible = sub_00000001408A4D90(&tClip, vMin, vMax);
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

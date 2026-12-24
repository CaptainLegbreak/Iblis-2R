// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& s)
    {
        if (this != &s)
            assign(s.pData, s.nSize);
        return *this;
    }
};

struct Float3_1404D0070
{
    float x, y, z;
};
struct Matrix_1404D0070
{
    __m128 r[4];
};
Matrix_1404D0070 sub_0000000140B52980(const Matrix_1404D0070& tMatrix);   // 0x0000000140B52980

// A named box in the space of its entity.
struct Area_1404D0070
{
    String_1400357E0 sName;                    // 0x00
    char pad_0028[0x20];
    Float3_1404D0070 vMin;                      // 0x48
    Float3_1404D0070 vMax;                      // 0x54
};
struct Place_1404D0070
{
    char pad_0000[0x40];
    Matrix_1404D0070 tWorld;                    // 0x40
    char pad_0080[0x50];
};
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

inline __m128 Load(const Float3_1404D0070& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd((const double*)&v.x));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
inline __m128 Transform(__m128 v, const Matrix_1404D0070& m)
{
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vResult = _mm_add_ps(_mm_mul_ps(x, m.r[0]), m.r[3]);
    vResult = _mm_add_ps(vResult, _mm_mul_ps(y, m.r[1]));
    return _mm_add_ps(vResult, _mm_mul_ps(z, m.r[2]));
}
inline bool LessOrEqual(__m128 a, __m128 b)
{
    return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7;
}

// Finds the name of the first area that holds a point.
struct Func_1404D0070
{
    bool& bFound;                              // 0x00
    String_1400357E0& sName;                   // 0x08
    __m128 vPoint;                             // 0x10

    void operator()(const entt::entity, const Place_1404D0070& tPlace, const Area_1404D0070& tArea) const
    {
        if (bFound)
            return;
        const __m128 vLocal = Transform(vPoint, sub_0000000140B52980(tPlace.tWorld));
        const __m128 vMin = Load(tArea.vMin);
        const __m128 vMax = Load(tArea.vMax);
        if (LessOrEqual(vMin, vLocal) && LessOrEqual(vLocal, vMax))
        {
            sName = tArea.sName;
            bFound = true;
        }
    }
};

// 0x00000001404D0070
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Place_1404D0070, const Area_1404D0070>::traverse<const Place_1404D0070, Func_1404D0070>(Func_1404D0070) const;

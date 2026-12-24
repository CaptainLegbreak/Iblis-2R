// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& s)
    {
        if (this != &s)
            assign(s.pData, s.nSize);
        return *this;
    }
};

struct Float3_14053E910
{
    float x, y, z;
};
struct Matrix_14053E910
{
    __m128 r[4];
};
Matrix_14053E910 sub_0000000140BCCD20(const Matrix_14053E910& tMatrix);   // 0x0000000140BCCD20

// A named box in the space of its entity.
struct Area_14053E910
{
    String_140035890 sName;                    // 0x00
    char pad_0028[0x20];
    Float3_14053E910 vMin;                      // 0x48
    Float3_14053E910 vMax;                      // 0x54
};
struct Place_14053E910
{
    char pad_0000[0x40];
    Matrix_14053E910 tWorld;                    // 0x40
    char pad_0080[0x50];
};
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

inline __m128 Load(const Float3_14053E910& v)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd((const double*)&v.x));
    const __m128 z = _mm_load_ss(&v.z);
    return _mm_movelh_ps(xy, z);
}
inline __m128 Transform(__m128 v, const Matrix_14053E910& m)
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
struct Func_14053E910
{
    bool& bFound;                              // 0x00
    String_140035890& sName;                   // 0x08
    __m128 vPoint;                             // 0x10

    void operator()(const entt::entity, const Place_14053E910& tPlace, const Area_14053E910& tArea) const
    {
        if (bFound)
            return;
        const __m128 vLocal = Transform(vPoint, sub_0000000140BCCD20(tPlace.tWorld));
        const __m128 vMin = Load(tArea.vMin);
        const __m128 vMax = Load(tArea.vMax);
        if (LessOrEqual(vMin, vLocal) && LessOrEqual(vLocal, vMax))
        {
            sName = tArea.sName;
            bFound = true;
        }
    }
};

// 0x000000014053E910
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Place_14053E910, const Area_14053E910>::traverse<const Place_14053E910, Func_14053E910>(Func_14053E910) const;

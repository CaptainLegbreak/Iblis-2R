// iblis: std:c++17
// Moves a layer with the camera: the first visit keeps its position, each later one places it by the camera's way from the
// layer's origin, scaled in x and z.
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

struct Vector3_14053BE20
{
    float x, y, z;
};

inline Vector3_14053BE20 operator-(const Vector3_14053BE20& a, const Vector3_14053BE20& b)
{
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

struct Matrix_14053BE20
{
    __m128 r[4];
};

struct Instance_1415BB0D0;
struct Panel_1405FA020
{
    char unk0x000[0x100];
    Vector3_14053BE20 tPosition;            // 0x100
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Panel_1405FA020* sub_0000000140872460();   // 0x0000000140872460

extern const __m128 g_0000000141650E80;   // 0x0000000141650E80
extern const __m128 g_00000001418233C0;   // 0x00000001418233C0

struct Transform_14053BE20
{
    char unk0x00[0x40];
    Matrix_14053BE20 tCurrent;              // 0x40
    Matrix_14053BE20 tPrevious;             // 0x80
    char unk0xC0[0x10];
};

struct Layer_14053BE20
{
    float fScale;                           // 0x00
    Vector3_14053BE20 tOrigin;              // 0x04
    __m128 vBase;                           // 0x10
    bool bPlaced;                           // 0x20
};

struct Pack_14053BE20
{
    Layer_14053BE20* pLayer;                // 0x00
    Transform_14053BE20* pTransform;        // 0x08
};

inline __m128 Load(const Vector3_14053BE20& v)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v))), _mm_load_ss(&v.z));
}

inline __m128 Select(__m128 vOff, __m128 vOn, __m128 vMask)
{
    const __m128 a = _mm_and_ps(vOn, vMask); const __m128 b = _mm_andnot_ps(vMask, vOff); return _mm_or_ps(a, b);

}

struct Visit_14053BE20
{
    void Visit(const Pack_14053BE20* pPack) const;
};

// 0x000000014053BE20
void Visit_14053BE20::Visit(const Pack_14053BE20* pPack) const
{
    Transform_14053BE20& tTransform = *pPack->pTransform;
    Layer_14053BE20& tLayer = *pPack->pLayer;
    Matrix_14053BE20 tMatrix = tTransform.tCurrent;
    if (tLayer.bPlaced)
    {
        sub_000000014085BA30();
        const Vector3_14053BE20 tCamera = sub_0000000140872460()->tPosition;
        const Vector3_14053BE20 tWay = tCamera - tLayer.tOrigin;
        const __m128 vScale = Select(g_0000000141650E80, _mm_set1_ps(tLayer.fScale), g_00000001418233C0);
        tMatrix.r[3] = _mm_add_ps(_mm_mul_ps(vScale, Load(tWay)), tLayer.vBase);
        tTransform.tPrevious = tTransform.tCurrent;
        tTransform.tCurrent = tMatrix;
    }
    else
    {
        tLayer.vBase = tMatrix.r[3];
        tLayer.bPlaced = true;
    }
}

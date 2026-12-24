// iblis: std:c++17
// Moves a layer with the camera: the first visit keeps its position, each later one places it by the camera's way from the
// layer's origin, scaled in x and z.
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

struct Vector3_1404CD580
{
    float x, y, z;
};

inline Vector3_1404CD580 operator-(const Vector3_1404CD580& a, const Vector3_1404CD580& b)
{
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

struct Matrix_1404CD580
{
    __m128 r[4];
};

struct Instance_14152C930;
struct Panel_14058B1F0
{
    char unk0x000[0x100];
    Vector3_1404CD580 tPosition;            // 0x100
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Panel_14058B1F0* sub_0000000140801220();   // 0x0000000140801220

extern const __m128 g_00000001415750D0;   // 0x00000001415750D0
extern const __m128 g_0000000141736700;   // 0x0000000141736700

struct Transform_1404CD580
{
    char unk0x00[0x40];
    Matrix_1404CD580 tCurrent;              // 0x40
    Matrix_1404CD580 tPrevious;             // 0x80
    char unk0xC0[0x10];
};

struct Layer_1404CD580
{
    float fScale;                           // 0x00
    Vector3_1404CD580 tOrigin;              // 0x04
    __m128 vBase;                           // 0x10
    bool bPlaced;                           // 0x20
};

struct Pack_1404CD580
{
    Layer_1404CD580* pLayer;                // 0x00
    Transform_1404CD580* pTransform;        // 0x08
};

inline __m128 Load(const Vector3_1404CD580& v)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v))), _mm_load_ss(&v.z));
}

inline __m128 Select(__m128 vOff, __m128 vOn, __m128 vMask)
{
    const __m128 a = _mm_and_ps(vOn, vMask); const __m128 b = _mm_andnot_ps(vMask, vOff); return _mm_or_ps(a, b);

}

struct Visit_1404CD580
{
    void Visit(const Pack_1404CD580* pPack) const;
};

// 0x00000001404CD580
void Visit_1404CD580::Visit(const Pack_1404CD580* pPack) const
{
    Transform_1404CD580& tTransform = *pPack->pTransform;
    Layer_1404CD580& tLayer = *pPack->pLayer;
    Matrix_1404CD580 tMatrix = tTransform.tCurrent;
    if (tLayer.bPlaced)
    {
        sub_00000001407EA880();
        const Vector3_1404CD580 tCamera = sub_0000000140801220()->tPosition;
        const Vector3_1404CD580 tWay = tCamera - tLayer.tOrigin;
        const __m128 vScale = Select(g_00000001415750D0, _mm_set1_ps(tLayer.fScale), g_0000000141736700);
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

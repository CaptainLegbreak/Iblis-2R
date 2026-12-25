#include <emmintrin.h>
struct JsonObject;
struct JsonRef_1405B19F0
{
    JsonObject* pObject;
    JsonRef_1405B19F0(const JsonRef_1405B19F0& other) : pObject(other.pObject) {}
};
struct Vector3_1405B19F0
{
    float a[3];
};

// XMLoadFloat3's SSE form: x and y as one 8-byte load, z alone, the fourth lane 0.
inline __m128 Load_1405B19F0(const Vector3_1405B19F0* pSource)
{
    __m128 vXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(pSource->a)));
    __m128 vZ = _mm_load_ss(&pSource->a[2]);
    return _mm_movelh_ps(vXY, vZ);
}

bool sub_0000000140758090(JsonRef_1405B19F0 tJson, const char* szName, Vector3_1405B19F0* pOut, bool bRequired);   // 0x0000000140758090

bool sub_0000000140757EE0(JsonRef_1405B19F0 tJson, const char* szName, __m128* pOut);   // 0x0000000140757EE0
struct Corners_1405B19F0
{
    float a[16];
};
void sub_00000001406FEF10(Corners_1405B19F0* pOut, const void* pUnused, const __m128* pExtents);   // 0x00000001406FEF10

struct Box_1405B19F0
{
    char unk0x00[0x4F];
    unsigned char b4F;                      // 0x4F
    char unk0x50[0x5A - 0x50];
    unsigned short n5A;                     // 0x5A
    char unk0x5C[0x60 - 0x5C];
    float vCenter[4];                       // 0x60
    float vRotation[4];                     // 0x70
    float vExtents[4];                      // 0x80
    Corners_1405B19F0 tCorners;             // 0x90
};

// Loads the box's "center", rotation and "extents" from JSON, computes its corners and marks it changed.
// 0x00000001405B19F0
void sub_00000001405B19F0(Box_1405B19F0* pThis, const JsonRef_1405B19F0& tJson)
{
    Vector3_1405B19F0 vCenter;
    __m128 vRotation;
    Vector3_1405B19F0 vExtents;
    sub_0000000140758090(tJson, "center", &vCenter, false);
    sub_0000000140757EE0(tJson, "orientation", &vRotation);
    sub_0000000140758090(tJson, "extents", &vExtents, false);
    _mm_storeu_ps(pThis->vCenter, Load_1405B19F0(&vCenter));
    _mm_storeu_ps(pThis->vRotation, vRotation);
    _mm_storeu_ps(pThis->vExtents, Load_1405B19F0(&vExtents));
    pThis->b4F = 2;
    pThis->n5A = 3;
    pThis->tCorners = Corners_1405B19F0();
    vRotation = _mm_loadu_ps(pThis->vExtents);
    sub_00000001406FEF10(&pThis->tCorners, nullptr, &vRotation);   // the original value of the second argument isn't known
}

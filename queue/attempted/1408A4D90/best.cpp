// Tests a box against the clip volume of a matrix: false when the box is wholly behind the eye,
// otherwise true only when, for every clip plane, some corner of the box lies inside it.
#include <xmmintrin.h>

struct Matrix_1408A4D90
{
    __m128 aRows[4];
};

extern const __m128 g_0000000141736550;   // 0x0000000141736550
extern const __m128 g_00000001417361B0;   // 0x00000001417361B0
extern const __m128 g_0000000141736570;   // 0x0000000141736570
extern const __m128 g_0000000141736090;   // 0x0000000141736090
extern const __m128 g_0000000141736560;   // 0x0000000141736560
extern const __m128 g_00000001417361C0;   // 0x00000001417361C0
extern const __m128 g_0000000141736590;   // 0x0000000141736590
// sign mask of every lane
extern const __m128 g_0000000141738BA0;   // 0x0000000141738BA0

union FloatBits_1408A4D90
{
    float f;
    unsigned int n;
};

__forceinline __m128 Corner_1408A4D90(__m128 vBase, __m128 vX, __m128 vY, __m128 vZ, __m128 vSelect)
{
    __m128 v = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vSelect, vSelect, 0x00), vX), vBase);
    v = _mm_add_ps(v, _mm_mul_ps(_mm_shuffle_ps(vSelect, vSelect, 0x55), vY));
    return _mm_add_ps(v, _mm_mul_ps(_mm_shuffle_ps(vSelect, vSelect, 0xAA), vZ));
}

__forceinline float GetW_1408A4D90(__m128 v)
{
    return _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xFF));
}

__forceinline unsigned char Outcode_1408A4D90(__m128 v)
{
    __m128 vNeg = _mm_xor_ps(v, g_0000000141738BA0);
    __m128 vNegW = _mm_shuffle_ps(vNeg, vNeg, 0xFF);
    __m128 vY = _mm_shuffle_ps(v, v, 0x55);
    __m128 vZ = _mm_shuffle_ps(v, v, 0xAA);
    float fLeft = _mm_cvtss_f32(_mm_sub_ss(vNegW, v));
    float fRight = _mm_cvtss_f32(_mm_add_ss(vNegW, v));
    float fBottom = _mm_cvtss_f32(_mm_sub_ss(vNegW, vY));
    float fTop = _mm_cvtss_f32(_mm_add_ss(vNegW, vY));
    float fNear = _mm_cvtss_f32(_mm_sub_ss(vNegW, vZ));
    float fFar = _mm_cvtss_f32(_mm_add_ss(vNegW, vZ));
    return (unsigned char)((*(unsigned int*)&fLeft >> 31)
        | ((*(unsigned int*)&fRight >> 30) & 2)
        | ((*(unsigned int*)&fBottom >> 29) & 4)
        | ((*(unsigned int*)&fTop >> 28) & 8)
        | ((*(unsigned int*)&fNear >> 27) & 0x10)
        | ((*(unsigned int*)&fFar >> 26) & 0x20));
}

// 0x00000001408A4D90
bool sub_00000001408A4D90(const Matrix_1408A4D90* pMatrix, const float* pMin, const float* pMax)
{
    __m128 vMin = _mm_loadu_ps(pMin);
    __m128 vExtent = _mm_sub_ps(_mm_loadu_ps(pMax), vMin);
    __m128 vBase = _mm_add_ps(_mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(vMin, vMin, 0x00), pMatrix->aRows[0]),
        _mm_mul_ps(_mm_shuffle_ps(vMin, vMin, 0x55), pMatrix->aRows[1])),
        _mm_mul_ps(_mm_shuffle_ps(vMin, vMin, 0xAA), pMatrix->aRows[2])),
        pMatrix->aRows[3]);
    __m128 vX = _mm_mul_ps(_mm_shuffle_ps(vExtent, vExtent, 0x00), pMatrix->aRows[0]);
    __m128 vY = _mm_mul_ps(_mm_shuffle_ps(vExtent, vExtent, 0x55), pMatrix->aRows[1]);
    __m128 vZ = _mm_mul_ps(_mm_shuffle_ps(vExtent, vExtent, 0xAA), pMatrix->aRows[2]);

    __m128 vCorner1 = Corner_1408A4D90(vBase, vX, vY, vZ, g_0000000141736550);
    __m128 vCorner2 = Corner_1408A4D90(vBase, vX, vY, vZ, g_00000001417361B0);
    __m128 vCorner3 = Corner_1408A4D90(vBase, vX, vY, vZ, g_0000000141736570);
    __m128 vCorner4 = Corner_1408A4D90(vBase, vX, vY, vZ, g_0000000141736090);
    __m128 vCorner5 = Corner_1408A4D90(vBase, vX, vY, vZ, g_0000000141736560);
    __m128 vCorner6 = Corner_1408A4D90(vBase, vX, vY, vZ, g_00000001417361C0);
    __m128 vCorner7 = Corner_1408A4D90(vBase, vX, vY, vZ, g_0000000141736590);

    if (GetW_1408A4D90(vBase) < 0.0f && GetW_1408A4D90(vCorner1) < 0.0f
        && GetW_1408A4D90(vCorner2) < 0.0f && GetW_1408A4D90(vCorner3) < 0.0f
        && GetW_1408A4D90(vCorner4) < 0.0f && GetW_1408A4D90(vCorner5) < 0.0f
        && GetW_1408A4D90(vCorner6) < 0.0f && GetW_1408A4D90(vCorner7) < 0.0f)
        return false;

    unsigned char nCodes = Outcode_1408A4D90(vBase);
    nCodes |= Outcode_1408A4D90(vCorner1);
    nCodes |= Outcode_1408A4D90(vCorner2);
    nCodes |= Outcode_1408A4D90(vCorner3);
    nCodes |= Outcode_1408A4D90(vCorner4);
    nCodes |= Outcode_1408A4D90(vCorner5);
    nCodes |= Outcode_1408A4D90(vCorner6);
    nCodes |= Outcode_1408A4D90(vCorner7);
    return nCodes == 0x3F;
}

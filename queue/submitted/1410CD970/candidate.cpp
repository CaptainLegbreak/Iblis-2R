#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60
extern const __m128i g_0000000141825850;   // 0x0000000141825850

struct Vector2_1410CD970
{
    float x;
    float y;
};

// An axis-aligned box: its centre twice (x, y, x, y) and its half extents twice.
struct Box_1410CD970
{
    float vCenter[4];
    float vExtents[4];
};

// Separating-axis test of a 2D triangle against a box: the box's two axes first, then the triangle's three edge normals.
// 0x00000001410CD970
bool sub_00000001410CD970(const Vector2_1410CD970* pA, const Vector2_1410CD970* pB, const Vector2_1410CD970* pC, const Box_1410CD970* pBox)
{
    // non-original: each vector is held in an array of one, which decides the registers
    __m128 vCenter[1];
    vCenter[0] = _mm_load_ps(pBox->vCenter);
    __m128 vA[1];
    vA[0] = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pA);
    __m128 vB[1];
    vB[0] = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pB);
    __m128 vC[1];
    vC[0] = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pC);
    __m128 vSign[1];
    vSign[0] = _mm_castsi128_ps(_mm_load_si128(&g_0000000141825850));
    vA[0] = _mm_sub_ps(_mm_movelh_ps(vA[0], vA[0]), vCenter[0]);
    vB[0] = _mm_sub_ps(_mm_movelh_ps(vB[0], vB[0]), vCenter[0]);
    vC[0] = _mm_sub_ps(_mm_movelh_ps(vC[0], vC[0]), vCenter[0]);
    __m128 vExtents[1];
    vExtents[0] = _mm_load_ps(pBox->vExtents);
    __m128 vMin[1];
    vMin[0] = _mm_min_ps(_mm_min_ps(_mm_xor_ps(vSign[0], vA[0]), _mm_xor_ps(vSign[0], vB[0])), _mm_xor_ps(vSign[0], vC[0]));
    if (_mm_movemask_ps(_mm_cmplt_ps(vExtents[0], vMin[0])))
        return false;

    __m128 vAC[1];
    vAC[0] = _mm_unpacklo_ps(vA[0], vC[0]);
    __m128 vBB[1];
    vBB[0] = _mm_unpacklo_ps(vB[0], vB[0]);
    __m128 vX[1];
    vX[0] = _mm_unpacklo_ps(vAC[0], vBB[0]);
    __m128 vY[1];
    vY[0] = _mm_unpackhi_ps(vAC[0], vBB[0]);
    __m128 vEdgeX[1];
    vEdgeX[0] = _mm_sub_ps(_mm_shuffle_ps(vX[0], vX[0], 0x89), vX[0]);
    __m128 vEdgeY[1];
    vEdgeY[0] = _mm_sub_ps(_mm_shuffle_ps(vY[0], vY[0], 0x89), vY[0]);
    __m128 vCross0[1];
    vCross0[0] = _mm_sub_ps(_mm_mul_ps(vEdgeX[0], vY[0]), _mm_mul_ps(vEdgeY[0], vX[0]));
    __m128 vCross1[1];
    vCross1[0] = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vY[0], vY[0], 0x12), vEdgeX[0]), _mm_mul_ps(_mm_shuffle_ps(vX[0], vX[0], 0x12), vEdgeY[0]));
    __m128 vRadius[1];
    vRadius[0] = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vExtents[0], vExtents[0], 0x00), _mm_and_ps(vEdgeY[0], g_00000001416CEA60)),
                                _mm_mul_ps(_mm_shuffle_ps(vExtents[0], vExtents[0], 0x55), _mm_and_ps(vEdgeX[0], g_00000001416CEA60)));
    __m128 vMax[1];
    vMax[0] = _mm_max_ps(vCross0[0], vCross1[0]);
    __m128 vLow[1];
    vLow[0] = _mm_max_ps(_mm_min_ps(vCross0[0], vCross1[0]), _mm_sub_ps(_mm_setzero_ps(), vMax[0]));
    return _mm_movemask_ps(_mm_cmplt_ps(vRadius[0], vLow[0])) == 0;
}

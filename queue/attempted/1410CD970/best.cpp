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
    __m128 vCenter = _mm_loadu_ps(pBox->vCenter);
    __m128 vA = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pA);
    __m128 vB = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pB);
    __m128 vC = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pC);
    __m128 vSign = _mm_castsi128_ps(_mm_load_si128(&g_0000000141825850));
    vA = _mm_sub_ps(_mm_movelh_ps(vA, vA), vCenter);
    vB = _mm_sub_ps(_mm_movelh_ps(vB, vB), vCenter);
    vC = _mm_sub_ps(_mm_movelh_ps(vC, vC), vCenter);
    __m128 vExtents = _mm_loadu_ps(pBox->vExtents);
    __m128 vMin = _mm_min_ps(_mm_min_ps(_mm_xor_ps(vSign, vA), _mm_xor_ps(vSign, vB)), _mm_xor_ps(vSign, vC));
    if (_mm_movemask_ps(_mm_cmplt_ps(vExtents, vMin)))
        return false;

    __m128 vAC = _mm_unpacklo_ps(vA, vC);
    __m128 vBB = _mm_unpacklo_ps(vB, vB);
    __m128 vX = _mm_unpacklo_ps(vAC, vBB);
    __m128 vY = _mm_unpackhi_ps(vAC, vBB);
    __m128 vEdgeX = _mm_sub_ps(_mm_shuffle_ps(vX, vX, 0x89), vX);
    __m128 vEdgeY = _mm_sub_ps(_mm_shuffle_ps(vY, vY, 0x89), vY);
    __m128 vCross0 = _mm_sub_ps(_mm_mul_ps(vEdgeX, vY), _mm_mul_ps(vEdgeY, vX));
    __m128 vCross1 = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vY, vY, 0x12), vEdgeX), _mm_mul_ps(_mm_shuffle_ps(vX, vX, 0x12), vEdgeY));
    __m128 vRadius = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vExtents, vExtents, 0x00), _mm_and_ps(vEdgeY, g_00000001416CEA60)),
                                _mm_mul_ps(_mm_shuffle_ps(vExtents, vExtents, 0x55), _mm_and_ps(vEdgeX, g_00000001416CEA60)));
    __m128 vMax = _mm_max_ps(vCross0, vCross1);
    __m128 vLow = _mm_max_ps(_mm_min_ps(vCross0, vCross1), _mm_sub_ps(_mm_setzero_ps(), vMax));
    return _mm_movemask_ps(_mm_cmplt_ps(vRadius, vLow)) == 0;
}

// Moves each triangle's corners along the line from the centroid to the third corner, by fScale times the corner's
// weight.
#include <xmmintrin.h>

extern const __m128 g_0000000141824E80;   // 0x0000000141824E80

struct Triangle_1407780B0
{
    short aCorners[3];
};

struct Weights_1407780B0
{
    float a[3];
};

struct Mesh_1407780B0
{
    char aUnknown000[0x80];
    Triangle_1407780B0* pTriangles;     // 0x80
    Weights_1407780B0* pWeights;        // 0x88
    char aUnknown090[0xEE - 0x90];
    short nTriangles;                   // 0xEE
    char aUnknown0F0[0x108 - 0xF0];
    __m128* pPositions;                 // 0x108
};

// 0x00000001407780B0
void sub_00000001407780B0(Mesh_1407780B0* pMesh, float fScale)
{
    __m128 vScale = _mm_set1_ps(fScale);
    __m128 vThird = g_0000000141824E80;
    for (int i = 0; i < pMesh->nTriangles; ++i)
    {
        __m128* pPositions = pMesh->pPositions;
        const short* pCorners = pMesh->pTriangles[i].aCorners;
        const float* pWeights = pMesh->pWeights[i].a;
        long long nB = pCorners[1];
        long long nC = pCorners[2];
        long long nA = pCorners[0];
        float fWeightB = pWeights[1];
        float fWeightC = pWeights[2];
        __m128 vB = pPositions[nB];
        __m128 vC = pPositions[nC];
        __m128 vCentroid = _mm_mul_ps(_mm_add_ps(_mm_add_ps(vB, pPositions[nA]), vC), vThird);
        __m128 vDelta = _mm_mul_ps(_mm_sub_ps(vC, vCentroid), vScale);
        pPositions[nA] = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(pWeights[0]), vDelta), pPositions[nA]);
        pMesh->pPositions[nB] = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fWeightB), vDelta), vB);
        pMesh->pPositions[nC] = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(fWeightC), vDelta), vC);
    }
}

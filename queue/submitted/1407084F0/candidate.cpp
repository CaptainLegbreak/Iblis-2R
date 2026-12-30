#include <xmmintrin.h>

struct Range_1407084F0
{
    unsigned short nFirst;                  // 0x00
    unsigned short nEnd;                    // 0x02
};
// The two particles that a thread of the cloth joins.
struct Thread_1407084F0
{
    short nA;                               // 0x00
    short nB;                               // 0x02
};
struct Cloth_1407084F0
{
    void* pUnk0x00;                         // 0x000
    const float* pInvMasses;                // 0x008
    char aUnk0x010[0x60];                   // 0x010
    const Thread_1407084F0* pThreads;       // 0x070
    const float* pLengths;                  // 0x078
    char aUnk0x080[0x88];                   // 0x080
    __m128* pPositions;                     // 0x108
};
static const __m128 g_0000000141737CF0 = { 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f, 1.1920929e-07f };   // 0x0000000141737CF0

inline __m128 Splat(float f) { return _mm_set1_ps(f); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
inline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
inline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
inline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
inline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }
inline void AddTo(__m128& p, __m128 v) { p = _mm_add_ps(p, v); }
inline void SubtractFrom(__m128& p, __m128 v) { p = _mm_sub_ps(p, v); }
inline __m128 VectorSet(float x, float y, float z, float w)
{
    const __m128 v = { x, y, z, w };
    return v;
}
// Four vectors to their x, y and z parts.
inline void Transpose(__m128& x, __m128& y, __m128& z, __m128 a, __m128 b, __m128 c, __m128 d)
{
    const __m128 t1 = _mm_unpacklo_ps(a, c);
    const __m128 t2 = _mm_unpacklo_ps(b, d);
    const __m128 t3 = _mm_unpackhi_ps(a, c);
    const __m128 t4 = _mm_unpackhi_ps(b, d);
    x = _mm_unpacklo_ps(t1, t2);
    y = _mm_unpackhi_ps(t1, t2);
    z = _mm_unpacklo_ps(t3, t4);
}

// Pulls the ends of the threads towards their lengths, four threads at a time; the threads of a range share no particle.
// 0x00000001407084F0
void sub_00000001407084F0(Cloth_1407084F0* pCloth, const Range_1407084F0* pRanges, short nRanges, float fStiffness)
{
    const __m128 vStiffness = Splat(fStiffness);
    const __m128 vEpsilon = g_0000000141737CF0;
    for (int i = 0; i < nRanges; ++i)
    {
        const Range_1407084F0* const pRange = &pRanges[i];
        const int nFirst = pRange->nFirst;
        const int nEnd = pRange->nEnd;
        for (int j = nFirst; j < nEnd; j += 4)
        {
            const Thread_1407084F0* const pThread = pCloth->pThreads + j;
            const int nA0 = pThread[0].nA;
            const int nB0 = pThread[0].nB;
            const int nA1 = pThread[1].nA;
            const int nB1 = pThread[1].nB;
            const int nA2 = pThread[2].nA;
            const int nB2 = pThread[2].nB;
            const int nA3 = pThread[3].nA;
            const int nB3 = pThread[3].nB;
            __m128 vA0 = pCloth->pPositions[nA0];
            __m128 vB0 = pCloth->pPositions[nB0];
            __m128 vA1 = pCloth->pPositions[nA1];
            __m128 vB1 = pCloth->pPositions[nB1];
            __m128 vA2 = pCloth->pPositions[nA2];
            __m128 vB2 = pCloth->pPositions[nB2];
            __m128 vA3 = pCloth->pPositions[nA3];
            __m128 vB3 = pCloth->pPositions[nB3];
            const __m128 vInvMassA = VectorSet(pCloth->pInvMasses[nA0], pCloth->pInvMasses[nA1], pCloth->pInvMasses[nA2], pCloth->pInvMasses[nA3]);
            const __m128 vInvMassB = VectorSet(pCloth->pInvMasses[nB0], pCloth->pInvMasses[nB1], pCloth->pInvMasses[nB2], pCloth->pInvMasses[nB3]);
            const __m128 vLength = _mm_load_ps(pCloth->pLengths + j);
            const __m128 vOut0 = Sub(vB0, vA0);
            const __m128 vOut1 = Sub(vB1, vA1);
            const __m128 vOut2 = Sub(vB2, vA2);
            const __m128 vOut3 = Sub(vB3, vA3);
            __m128 x;
            __m128 y;
            __m128 z;
            Transpose(x, y, z, vOut0, vOut1, vOut2, vOut3);
            const __m128 vSquare = Add(Add(Add(Mul(x, x), Mul(y, y)), Mul(z, z)), vEpsilon);
            const __m128 vInvLength = _mm_rsqrt_ps(vSquare);
            const __m128 vCorrection = Sub(vStiffness, Mul(Mul(vStiffness, vLength), vInvLength));
            const __m128 vInvMass = _mm_rcp_ps(Add(vInvMassA, vInvMassB));
            const __m128 vScaleA = Mul(Mul(vCorrection, vInvMassA), vInvMass);
            const __m128 vScaleB = Mul(Mul(vCorrection, vInvMassB), vInvMass);
            AddTo(vA0, Mul(SplatX(vScaleA), vOut0));
            SubtractFrom(vB0, Mul(SplatX(vScaleB), vOut0));
            AddTo(vA1, Mul(SplatY(vScaleA), vOut1));
            SubtractFrom(vB1, Mul(SplatY(vScaleB), vOut1));
            AddTo(vA2, Mul(SplatZ(vScaleA), vOut2));
            SubtractFrom(vB2, Mul(SplatZ(vScaleB), vOut2));
            AddTo(vA3, Mul(SplatW(vScaleA), vOut3));
            SubtractFrom(vB3, Mul(SplatW(vScaleB), vOut3));
            pCloth->pPositions[nA0] = vA0;
            pCloth->pPositions[nB0] = vB0;
            pCloth->pPositions[nA1] = vA1;
            pCloth->pPositions[nB1] = vB1;
            pCloth->pPositions[nA2] = vA2;
            pCloth->pPositions[nB2] = vB2;
            pCloth->pPositions[nA3] = vA3;
            pCloth->pPositions[nB3] = vB3;
        }
    }
}

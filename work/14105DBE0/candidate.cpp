union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    int m128i_i32[4];
};
union __declspec(intrin_type) __declspec(align(8)) __m64
{
    unsigned long long m64_u64;
    float m64_f32[2];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" void _mm_store_ss(float* p, __m128 a);
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_rsqrt_ss(__m128 tValue);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sqrt_ps(__m128 a);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_andnot_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmplt_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpeq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ps(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);
extern "C" __m128i _mm_cvtsi32_si128(int n);
extern "C" __m128i _mm_and_si128(__m128i a, __m128i b);
extern "C" __m128i _mm_or_si128(__m128i a, __m128i b);
extern "C" __m128i _mm_slli_si128(__m128i a, int n);
extern "C" __m128i _mm_srli_si128(__m128i a, int n);
extern "C" __m128i _mm_castps_si128(__m128 a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, int imm);
extern "C" __m128 _mm_movehl_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_movelh_ps(__m128 a, __m128 b);
extern "C" void _mm_storel_pi(__m64* p, __m128 a);

extern const __m128 g_0000000141825180;   // 0x0000000141825180
extern const __m128i g_0000000141824210;   // 0x0000000141824210
extern float g_0000000141822600;          // 0x0000000141822600
extern float g_0000000142068548;          // 0x0000000142068548

struct Span_14105DBE0
{
    float* pData;
    int nCount;
};

struct Track_14105DBE0
{
    void* pObject;
    float* pData;
    int nCount;
};

struct VTable_14105DBE0
{
    void* aSlots[12];
};

struct VObject_14105DBE0
{
    VTable_14105DBE0* pVTable;
};

struct Vec3_14105DBE0
{
    float x, y, z;
};

void sub_000000014107A750(Track_14105DBE0* pTrack, int nMode, Span_14105DBE0* pOut,
                          int nOffset, int nCount);   // 0x000000014107A750
void sub_0000000141079AD0(int nMode, Span_14105DBE0* pDst, Span_14105DBE0* pSrc);   // 0x0000000141079AD0
void sub_0000000140F16C70(const float* pSrc, float* pDst1, float* pDst2,
                          unsigned int nCount);   // 0x0000000140F16C70

inline float SqrtEst3_14105DBE0(float x)
{
    __m128 v = _mm_set_ss(x);
    __m128 tInf = _mm_and_ps(_mm_cmpeq_ps(_mm_set_ss(g_0000000142068548), v), v);
    __m128 r = _mm_add_ss(_mm_rsqrt_ss(v), tInf);
    __m128 tNonZero = _mm_cmpneq_ps(_mm_setzero_ps(), v);
    r = _mm_and_ps(_mm_mul_ss(r, v), tNonZero);
    return _mm_cvtss_f32(r);
}
// 0x000000014105DBE0
char* sub_000000014105DBE0(char* pOut, float fA, float fB, int nStride, int nCount,
                           int nUnused6, Track_14105DBE0* pTrack, float fThreshold)
{
    if (nCount == 0)
        return pOut;

    const __m128 vOne = g_0000000141825180;
    const __m128i vMaskI = g_0000000141824210;
    const __m128 vMask = _mm_castsi128_ps(vMaskI);
    const __m128 vA = _mm_shuffle_ps(_mm_set_ss(fA), _mm_set_ss(fA), 0);
    const __m128 vB = _mm_shuffle_ps(_mm_set_ss(fB), _mm_set_ss(fB), 0);
    const __m128 vT = _mm_shuffle_ps(_mm_set_ss(fThreshold), _mm_set_ss(fThreshold), 0);
    const __m128 vOneS = _mm_set_ss(g_0000000141822600);

    float buf[256];
    float* aBuf = buf;
    float* bBuf = buf + 128;
    int nTotal = nCount;
    int nRemaining = nTotal;
    char* pCur = pOut;

    while (nRemaining > 0)
    {
        int nOffset = nTotal - nRemaining;
        int nChunk = nRemaining > 64 ? 64 : nRemaining;
        int nAligned = (nChunk + 3) & ~3;

        Span_14105DBE0 spanA;
        spanA.pData = aBuf;
        spanA.nCount = nChunk;
        Span_14105DBE0 spanB;
        spanB.pData = aBuf + nAligned;
        spanB.nCount = nChunk;

        sub_000000014107A750(pTrack, 1, &spanA, nOffset, nChunk);

        if (pTrack->pData != 0 && pTrack->nCount != 0)
        {
            Span_14105DBE0 src;
            src.pData = pTrack->pData;
            src.nCount = pTrack->nCount;
            if (nOffset + nChunk != 0)
            {
                Span_14105DBE0 view;
                view.pData = pTrack->pData + nOffset;
                view.nCount = nChunk;
                src = view;
            }
            sub_0000000141079AD0(1, &spanB, &src);
        }
        else if (pTrack->pObject != 0)
        {
            VObject_14105DBE0* pObj = (VObject_14105DBE0*)pTrack->pObject;
            ((void (*)(void*, Span_14105DBE0*))pObj->pVTable->aSlots[11])(pObj, &spanB);
        }

        sub_0000000140F16C70(aBuf, bBuf, bBuf + nAligned, (unsigned int)nAligned);

        const unsigned int* pEnc = (const unsigned int*)(aBuf + nAligned);
        float* pZ = bBuf;
        float* pEnd = pZ + nChunk;

        for (; pZ <= pEnd - 4; pZ += 4, pEnc += 4)
        {
            __m128 vEnc = _mm_loadu_ps((const float*)pEnc);
            __m128i vEncI = _mm_castps_si128(vEnc);

            __m128 vLow = _mm_and_ps(vMask, vEnc);
            __m128i vLowI = _mm_castps_si128(vLow);
            vLowI = _mm_or_si128(_mm_srli_si128(vLowI, 15), _mm_slli_si128(vLowI, 1));
            __m128i vHighFirst = _mm_or_si128(_mm_slli_si128(vEncI, 14), _mm_srli_si128(vEncI, 2));
            __m128 vHigh = _mm_and_ps(vMask, _mm_castsi128_ps(vHighFirst));
            __m128i vHighI = _mm_castps_si128(vHigh);
            vHighI = _mm_or_si128(_mm_srli_si128(vHighI, 15), _mm_slli_si128(vHighI, 1));

            __m128 va = _mm_sub_ps(_mm_or_ps(_mm_castsi128_ps(vLowI), vOne), vOne);
            __m128 vb = _mm_sub_ps(_mm_or_ps(_mm_castsi128_ps(vHighI), vOne), vOne);
            va = _mm_add_ps(va, va);

            __m128 vCond = _mm_cmplt_ps(vb, vT);
            __m128 vF = _mm_or_ps(_mm_and_ps(vCond, vB), _mm_andnot_ps(vCond, vA));

            __m128 vAF = _mm_mul_ps(va, vF);
            __m128 vF2 = _mm_mul_ps(vF, vF);
            __m128 vY = _mm_sub_ps(vF, vAF);
            __m128 vScale2 = _mm_sub_ps(vF2, _mm_mul_ps(vY, vY));
            __m128 vScale = _mm_sqrt_ps(vScale2);

            __m128 vZv = _mm_mul_ps(vScale, _mm_loadu_ps(pZ));
            __m128 vXv = _mm_mul_ps(vScale, _mm_loadu_ps(pZ + nAligned));

            __m128 t0 = _mm_movelh_ps(vXv, vY);
            __m128 t1 = _mm_movehl_ps(vY, vXv);
            __m128 p0 = _mm_shuffle_ps(t0, vZv, 0x88);
            __m128 p1 = _mm_shuffle_ps(t0, vZv, 0xdd);
            __m128 p2 = _mm_shuffle_ps(t1, vZv, 0xa8);
            __m128 p3 = _mm_shuffle_ps(t1, vZv, 0xfd);
            _mm_storel_pi((__m64*)pCur, p0);
            _mm_store_ss((float*)(pCur + 8), _mm_movehl_ps(p0, p0));
            pCur += nStride;
            _mm_storel_pi((__m64*)pCur, p1);
            _mm_store_ss((float*)(pCur + 8), _mm_movehl_ps(p1, p1));
            pCur += nStride;
            _mm_storel_pi((__m64*)pCur, p2);
            _mm_store_ss((float*)(pCur + 8), _mm_movehl_ps(p2, p2));
            pCur += nStride;
            _mm_storel_pi((__m64*)pCur, p3);
            _mm_store_ss((float*)(pCur + 8), _mm_movehl_ps(p3, p3));
            pCur += nStride;
        }

        for (; pZ < pEnd; pZ++, pEnc++, pCur += nStride)
        {
            unsigned int d = *pEnc;
            unsigned int lo = ((d & 0x7fff) | 0x3f8000) << 8;
            unsigned int hi = ((d >> 8) & 0x7fff00) | 0x3f800000;
            __m128 va = _mm_sub_ss(_mm_castsi128_ps(_mm_cvtsi32_si128((int)lo)), vOneS);
            __m128 vb = _mm_sub_ss(_mm_castsi128_ps(_mm_cvtsi32_si128((int)hi)), vOneS);
            vb = _mm_shuffle_ps(vb, vb, 0);
            __m128 vc = _mm_cmplt_ps(vb, vT);
            __m128 vf = _mm_or_ps(_mm_and_ps(vc, vB), _mm_andnot_ps(vc, vA));
            va = _mm_add_ss(va, va);
            __m128 vy0 = _mm_sub_ss(vOneS, va);
            __m128 vy0sq = _mm_mul_ss(vy0, vy0);
            __m128 vy = _mm_mul_ss(vy0, vf);
            __m128 vh2 = _mm_sub_ss(vOneS, vy0sq);
            float h2 = _mm_cvtss_f32(vh2);
            float scaleVal = SqrtEst3_14105DBE0(h2);
            __m128 r = _mm_set_ss(scaleVal);
            __m128 vscale = _mm_mul_ss(r, vf);
            __m128 vx = _mm_mul_ss(_mm_load_ss(pZ + nAligned), vscale);
            _mm_store_ss((float*)pCur, vx);
            _mm_store_ss((float*)(pCur + 4), vy);
            __m128 vz = _mm_mul_ss(_mm_load_ss(pZ), vscale);
            _mm_store_ss((float*)(pCur + 8), vz);
        }

        nRemaining -= nChunk;
    }
    return pCur;
}

#include <new>
#include <string.h>
#include <xmmintrin.h>

struct Matrix_140F88620
{
    __m128 tX;                              // 0x00
    __m128 tY;                              // 0x10
    __m128 tZ;                              // 0x20
    __m128 tW;                              // 0x30

    Matrix_140F88620() {}
    void Set(const Matrix_140F88620& t)
    {
        _mm_storeu_ps((float*)&tX, t.tX);
        _mm_storeu_ps((float*)&tY, t.tY);
        _mm_storeu_ps((float*)&tZ, t.tZ);
        _mm_storeu_ps((float*)&tW, t.tW);
    }
    void CopyTo(float* p) const
    {
        _mm_storeu_ps(p, tX);
        _mm_storeu_ps(p + 4, tY);
        _mm_storeu_ps(p + 8, tZ);
        _mm_storeu_ps(p + 12, tW);
    }
    Matrix_140F88620(__m128 a, __m128 b, __m128 c, __m128 d) : tX(a), tY(b), tZ(c), tW(d) {}
};
inline void Store(Matrix_140F88620* p, const Matrix_140F88620& t) { p->Set(t); }
struct MatrixU
{
    float a[16];
    operator Matrix_140F88620() const { return Matrix_140F88620(_mm_loadu_ps(a), _mm_loadu_ps(a + 4), _mm_loadu_ps(a + 8), _mm_loadu_ps(a + 12)); }
};
// A run of matrices; a stride of 0 repeats the first one.
struct Matrices_140F88620
{
    Matrix_140F88620* pData;                // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Matrices_140F88620() : pData(nullptr), nCount(0), nStride(0) {}
    Matrices_140F88620(const Matrices_140F88620& t) : pData(t.pData), nCount(t.nCount), nStride(t.nStride) {}
    
    Matrices_140F88620(Matrix_140F88620* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
inline Matrices_140F88620 One(const Matrices_140F88620& t) { return Matrices_140F88620(t.pData, t.nCount, 0); }
inline Matrices_140F88620 View(const Matrices_140F88620& t) { return Matrices_140F88620(t.pData, t.nCount, t.nStride); }
struct Ids_140F88620
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};
struct Index_140F88620
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60, the index that stands for none
extern const __m128 g_00000001415E6C00;   // 0x00000001415E6C00

// Where an effect stands now and where it stood a frame ago.
struct Effect_140F88620
{
    char a00[0x48];
    const float* pNow;                      // 0x48
    const float* pBefore;                   // 0x50
    const float* pVelocity;                 // 0x58
};
struct Pool_140F88620
{
    char a00[0x1D8];
    Effect_140F88620*** pppPages;           // 0x1D8
};
struct Scene_140F88620
{
    char a00[0x10];
    Pool_140F88620* pPool;                  // 0x10
};
struct Context_140F88620
{
    char a00[0x98];
    Scene_140F88620* pScene;                // 0x98
    char aA0[0x70];
    float fTime;                            // 0x110

    Effect_140F88620** Find(int nId) const
    {
        if (nId >= 0)
        {
            const unsigned int nLow = (unsigned int)nId & 0x1FF;
            const unsigned int nHigh = (unsigned int)nId >> 9;
            Effect_140F88620** const pp = &pScene->pPool->pppPages[nHigh][nLow];
            return *pp == nullptr ? nullptr : pp;
        }
        return nullptr;
    }
};

inline __m128 Rate(const Effect_140F88620* p, int i, __m128 v) { return _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(p->pNow + 4 * i), _mm_loadu_ps(p->pBefore + 4 * i)), v); }

// For each effect named, how fast it moves and turns: the change of its matrix over the last frame. Runs of the same
// effect are filled in one go, and when all are the same only the first is written.
// 0x0000000140F88620
Matrices_140F88620* sub_0000000140F88620(Matrices_140F88620* pResult, const Matrices_140F88620& tOut, const Ids_140F88620& tIds, const Context_140F88620* pContext)
{
    Matrices_140F88620& tResult = *new (pResult) Matrices_140F88620;
    const float fPerSecond = pContext->fTime > 1.0e-12f ? 1.0f / pContext->fTime : 0.0f;
    Matrix_140F88620 tMatrix;
    unsigned int nLast = 0xFFFFFFFF;
    unsigned int nStart = 0xFFFFFFFF;
    for (unsigned int i = 0; i < tIds.nCount; ++i)
    {
        if (nLast == tIds.pData[i])
            continue;
        if (nStart != g_0000000141C48F60)
        {
            Matrix_140F88620* const pData = tOut.pData;
            while (nStart <= i)
                pData[nStart++].Set(tMatrix);
        }
        nLast = tIds.pData[i];
        const Effect_140F88620* const pEffect = *pContext->Find(nLast);
        const __m128* const pBefore = (const __m128*)pEffect->pBefore;
        const __m128* const pNow = (const __m128*)pEffect->pNow;
        const __m128 vPerSecond = _mm_set1_ps(fPerSecond);
        tMatrix.tW = _mm_and_ps(_mm_loadu_ps(pEffect->pVelocity), g_00000001415E6C00);
        tMatrix.tX = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps((const float*)(pNow + 0)), _mm_loadu_ps((const float*)(pBefore + 0))), vPerSecond);
        tMatrix.tY = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps((const float*)(pNow + 1)), _mm_loadu_ps((const float*)(pBefore + 1))), vPerSecond);
        tMatrix.tZ = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps((const float*)(pNow + 2)), _mm_loadu_ps((const float*)(pBefore + 2))), vPerSecond);
        nStart = i;
    }
    Matrix_140F88620* const pData = tOut.pData;
    if (nStart == 0)
    {
        pData[0] = tMatrix;
        const Matrices_140F88620 tOne(tOut.pData, tOut.nCount, 0);
        _mm_storeu_ps((float*)&tResult, _mm_loadu_ps((const float*)&tOne));
        return pResult;
    }
    while (nStart < tIds.nCount)
        pData[nStart++].Set(tMatrix);
    tResult = View(tOut);
    return pResult;
}

// Advances a translation animation by the frame time: lerps the transform's translation row between the two keys
// and, when the transform tracks history (mask 0xFFFFF), shifts the current and previous matrices down; removes the
// animation component once its time has reached its duration.
#include <xmmintrin.h>

struct Registry_1408342B0;
void sub_000000014058EE40(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x000000014058EE40

struct Float4x4_1405AF4C0
{
    __m128 r[4];
};

struct Transforms_1405AF4C0
{
    Float4x4_1405AF4C0 tCurrent;            // 0x00
    Float4x4_1405AF4C0 tPrevious;           // 0x40
    Float4x4_1405AF4C0 tOlder;              // 0x80
    unsigned int nMask;                     // 0xC0
};

struct Animation_1405AF4C0
{
    __m128 vEnd;                            // 0x00
    __m128 vStart;                          // 0x10
    float fDuration;                        // 0x20
    float fTime;                            // 0x24
};

struct Context_1405AF4C0
{
    float fDeltaTime;                       // 0x00
    Registry_1408342B0** ppRegistry;        // 0x08
};

struct Args_1405AF4C0
{
    Animation_1405AF4C0* pAnimation;        // 0x00
    Transforms_1405AF4C0* pTransforms;      // 0x08
    unsigned int nEntity;                   // 0x10
};

// 0x00000001405AF4C0
void sub_00000001405AF4C0(Context_1405AF4C0* pContext, Args_1405AF4C0* pArgs)
{
    Animation_1405AF4C0* pAnimation = pArgs->pAnimation;
    Transforms_1405AF4C0* pTransforms = pArgs->pTransforms;
    unsigned int nEntity = pArgs->nEntity;
    pAnimation->fTime += pContext->fDeltaTime;
    float t = pAnimation->fTime / pAnimation->fDuration;
    t = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
    __m128 r0 = _mm_loadu_ps((float*)&pTransforms->tCurrent.r[0]);
    __m128 r1 = _mm_loadu_ps((float*)&pTransforms->tCurrent.r[1]);
    __m128 r2 = _mm_loadu_ps((float*)&pTransforms->tCurrent.r[2]);
    __m128 r3 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(1.0f - t), pAnimation->vStart), _mm_mul_ps(_mm_set1_ps(t), pAnimation->vEnd));
    _mm_storeu_ps((float*)&pTransforms->tCurrent.r[0], r0);
    _mm_storeu_ps((float*)&pTransforms->tCurrent.r[1], r1);
    _mm_storeu_ps((float*)&pTransforms->tCurrent.r[2], r2);
    _mm_storeu_ps((float*)&pTransforms->tCurrent.r[3], r3);
    if ((pTransforms->nMask & 0xFFFFF) == 0xFFFFF)
    {
        __m128 p0 = _mm_loadu_ps((float*)&pTransforms->tPrevious.r[0]);
        __m128 p1 = _mm_loadu_ps((float*)&pTransforms->tPrevious.r[1]);
        _mm_storeu_ps((float*)&pTransforms->tOlder.r[0], p0);
        __m128 p2 = _mm_loadu_ps((float*)&pTransforms->tPrevious.r[2]);
        _mm_storeu_ps((float*)&pTransforms->tOlder.r[1], p1);
        __m128 p3 = _mm_loadu_ps((float*)&pTransforms->tPrevious.r[3]);
        _mm_storeu_ps((float*)&pTransforms->tPrevious.r[0], r0);
        _mm_storeu_ps((float*)&pTransforms->tPrevious.r[1], r1);
        _mm_storeu_ps((float*)&pTransforms->tOlder.r[2], p2);
        _mm_storeu_ps((float*)&pTransforms->tPrevious.r[2], r2);
        _mm_storeu_ps((float*)&pTransforms->tOlder.r[3], p3);
        _mm_storeu_ps((float*)&pTransforms->tPrevious.r[3], r3);
    }
    if (pAnimation->fTime >= pAnimation->fDuration)
        sub_000000014058EE40(*pContext->ppRegistry, nEntity);
}

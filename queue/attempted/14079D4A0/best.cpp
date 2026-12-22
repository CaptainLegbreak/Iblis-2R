// Steps a body's velocity toward its target (a spring through two 3x4 matrices, damped), clamps it to the body's
// maximum speed, and moves the attached point and its offset by the change.
#include <xmmintrin.h>

struct Point_14079D4A0
{
    float aPosition[4];                     // 0x00
    float aOffset[4];                       // 0x10
};

struct Body_14079D4A0
{
    char unk0x00[0x30];
    float aVelocity[4];                     // 0x30
    __m128 aSpring[3];                      // 0x40
    __m128 aSpread[3];                      // 0x70  (the rows at 0x80, 0x90, 0xA0)
    char unk0xA0pad[0x10];
    __m128 aResponse[3];                    // 0xC0
    char unk0xF0[0x10];
    float aTarget[4];                       // 0x100
    float fDamping;                         // 0x110
    float fSpeedScale;                      // 0x114
};

struct World_14079D4A0
{
    __m128 vMaxSpeed;                       // 0x00
    char unk0x10[0x38];
    Point_14079D4A0* pPoints;               // 0x48
};

struct Link_14079D4A0
{
    char unk0x00[0x94];
    float fStep;                            // 0x94
    char unk0x98[0x34];
    int nPoint;                             // 0xCC
};

static __forceinline __m128 Splat(__m128 v, int) { return v; }

// 0x000000014079D4A0
void sub_000000014079D4A0(Body_14079D4A0* pBody, World_14079D4A0* pWorld, Link_14079D4A0* pLink)
{
    Point_14079D4A0* pPoint = &pWorld->pPoints[pLink->nPoint];
    const __m128 vVelocity = _mm_loadu_ps(pBody->aVelocity);
    const __m128 vOffset = _mm_loadu_ps(pPoint->aOffset);
    const __m128 vPosition = _mm_loadu_ps(pPoint->aPosition);
    __m128 vAt = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vOffset, vOffset, 0x55), pBody->aSpring[1]), _mm_mul_ps(_mm_shuffle_ps(vOffset, vOffset, 0x00), pBody->aSpring[0]));
    vAt = _mm_add_ps(vAt, _mm_mul_ps(_mm_shuffle_ps(vOffset, vOffset, 0xAA), pBody->aSpring[2]));
    vAt = _mm_add_ps(vAt, vPosition);
    __m128 vError = _mm_sub_ps(_mm_sub_ps(_mm_loadu_ps(pBody->aTarget), vAt), _mm_mul_ps(_mm_set1_ps(pBody->fDamping), vVelocity));
    __m128 vNew = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vError, vError, 0x55), pBody->aResponse[1]), _mm_mul_ps(_mm_shuffle_ps(vError, vError, 0x00), pBody->aResponse[0]));
    vNew = _mm_add_ps(vNew, _mm_mul_ps(_mm_shuffle_ps(vError, vError, 0xAA), pBody->aResponse[2]));
    vNew = _mm_add_ps(vNew, vVelocity);
    _mm_storeu_ps(pBody->aVelocity, vNew);
    const __m128 vLimit = _mm_mul_ps(_mm_set1_ps(pBody->fSpeedScale), pWorld->vMaxSpeed);
    __m128 vSquare = _mm_mul_ps(vNew, vNew);
    const __m128 vYZ = _mm_shuffle_ps(vSquare, vSquare, 0x99);
    vSquare = _mm_add_ss(vSquare, vYZ);
    vSquare = _mm_add_ss(vSquare, _mm_shuffle_ps(vYZ, vYZ, 0x55));
    if (_mm_movemask_ps(_mm_cmplt_ps(_mm_mul_ps(vLimit, vLimit), _mm_shuffle_ps(vSquare, vSquare, 0x00))) == 0xF)
    {
        const __m128 vScale = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(vSquare));
        vNew = _mm_mul_ps(_mm_mul_ps(vNew, _mm_shuffle_ps(vScale, vScale, 0x00)), vLimit);
        _mm_storeu_ps(pBody->aVelocity, vNew);
    }
    const __m128 vDelta = _mm_sub_ps(vNew, vVelocity);
    __m128 vTurn = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vDelta, vDelta, 0x55), pBody->aSpread[2]), _mm_mul_ps(_mm_shuffle_ps(vDelta, vDelta, 0x00), pBody->aSpread[1]));
    vTurn = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vDelta, vDelta, 0xAA), *(const __m128*)((const char*)pBody + 0xA0)), vTurn);
    _mm_storeu_ps(pWorld->pPoints[pLink->nPoint].aPosition, _mm_add_ps(_mm_mul_ps(_mm_set1_ps(pLink->fStep), vDelta), vPosition));
    _mm_storeu_ps(pWorld->pPoints[pLink->nPoint].aOffset, _mm_add_ps(vTurn, vOffset));
}

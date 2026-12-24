union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_andnot_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_or_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_xor_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmplt_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_set_ss(float a);
extern "C" __m128 _mm_sqrt_ss(__m128 a);
extern "C" __m128 _mm_div_ss(__m128 a, __m128 b);

extern const __m128 g_0000000141577EA0;   // 0x0000000141577EA0
extern const __m128 g_0000000141738BA0;   // 0x0000000141738BA0

struct Vec4_1406F39D0 { float f[4]; };

struct Pose_1406F39D0
{
    Vec4_1406F39D0 tPosition;               // 0x00
    Vec4_1406F39D0 tRotation;               // 0x10
};

struct Blend_1406F39D0
{
    char aPad00[0x10];
    Pose_1406F39D0 tPose;                   // 0x10
    char aPad30[0x20];
    Vec4_1406F39D0 tFromPosition;           // 0x50
    Vec4_1406F39D0 tFromRotation;           // 0x60
    Vec4_1406F39D0 tOffset;                 // 0x70
    Vec4_1406F39D0 tToPosition;             // 0x80
    Vec4_1406F39D0 tToRotation;             // 0x90
    char aPadA0[0x120];
};

struct Fixed_1406F39D0
{
    Vec4_1406F39D0 tRotation;               // 0x00
    Vec4_1406F39D0 tPosition;               // 0x10
    char aPad20[0x30];
};

struct Context_1406F39D0
{
    char aPad000[0x501];
    bool bBlend;                            // 0x501
    bool bPaused;                           // 0x502
    char aPad503[0xF5];
    Blend_1406F39D0* pBlends;               // 0x5F8
    char aPad600[0x10];
    Fixed_1406F39D0* pFixed;                // 0x610
};

struct Node_1406F39D0
{
    char aPad00[0x38];
    int nIndex;                             // 0x38
    char aPad3C[0x5C];
    unsigned char nKind;                    // 0x98

    Pose_1406F39D0* GetPose(Pose_1406F39D0* pOut, const Context_1406F39D0* pContext) const;
};

static inline __m128 Dot4(__m128 a, __m128 b)
{
    __m128 tProduct = _mm_mul_ps(a, b);
    __m128 tSwap = _mm_shuffle_ps(tProduct, tProduct, 0xB1);
    tProduct = _mm_add_ps(tProduct, tSwap);
    tSwap = _mm_shuffle_ps(tProduct, tProduct, 0x4E);
    return _mm_add_ps(tSwap, tProduct);
}

static inline __m128 Select(__m128 v1, __m128 v2, __m128 control)
{
    __m128 t1 = _mm_andnot_ps(control, v1);
    __m128 t2 = _mm_and_ps(v2, control);
    return _mm_or_ps(t1, t2);
}

static inline __m128 Lerp(__m128 v0, __m128 v1, __m128 t)
{
    __m128 length = _mm_sub_ps(v1, v0);
    __m128 scale = _mm_mul_ps(length, t);
    return _mm_add_ps(scale, v0);
}

// 0x00000001406F39D0
Pose_1406F39D0* Node_1406F39D0::GetPose(Pose_1406F39D0* pOut, const Context_1406F39D0* pContext) const
{
    if (nKind == 1)
    {
    const Blend_1406F39D0& rBlend = pContext->pBlends[nIndex];
    if (!pContext->bBlend || pContext->bPaused)
    {
        const __m128 tRotation = _mm_loadu_ps(rBlend.tPose.tRotation.f);
        const __m128 tPosition = _mm_loadu_ps(rBlend.tPose.tPosition.f);
        _mm_storeu_ps(pOut->tPosition.f, tPosition);
        _mm_storeu_ps(pOut->tRotation.f, tRotation);
        return pOut;
    }

    const __m128 tFrom = _mm_loadu_ps(rBlend.tFromRotation.f);
    const __m128 tTo = _mm_loadu_ps(rBlend.tToRotation.f);
    const __m128 tFactor = g_0000000141577EA0;
    const __m128 tMask = _mm_cmplt_ps(tFactor, Dot4(tTo, tFrom));
    const __m128 tNear = Select(_mm_xor_ps(g_0000000141738BA0, tFrom), tFrom, tMask);
    const __m128 tLerp = Lerp(tTo, tNear, tFactor);
    const __m128 tLength = Dot4(tLerp, tLerp);
    const __m128 tScale = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(tLength));
    const __m128 tRotation = _mm_mul_ps(_mm_shuffle_ps(tScale, tScale, 0), tLerp);

    const __m128 tOffset = _mm_loadu_ps(rBlend.tOffset.f);
    const __m128 tRotYZX = _mm_shuffle_ps(tRotation, tRotation, 0xC9);
    _mm_storeu_ps(pOut->tRotation.f, tRotation);
    __m128 tCross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(tOffset, tOffset, 0xC9), tRotation), _mm_mul_ps(tRotYZX, tOffset));
    const __m128 tTemp = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(tRotation, tRotation, 0xFF), tOffset), _mm_shuffle_ps(tCross, tCross, 0xC9));
    __m128 tCross2 = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(tTemp, tTemp, 0xC9), tRotation), _mm_mul_ps(tTemp, tRotYZX));
    tCross2 = _mm_shuffle_ps(tCross2, tCross2, 0xC9);
    const __m128 tRotated = _mm_add_ps(_mm_add_ps(tCross2, tCross2), tOffset);

    const __m128 tToPosition = _mm_loadu_ps(rBlend.tToPosition.f);
    const __m128 tPosition = Lerp(tToPosition, _mm_loadu_ps(rBlend.tFromPosition.f), tFactor);
    _mm_storeu_ps(pOut->tPosition.f, _mm_sub_ps(tPosition, tRotated));
    return pOut;
    }
    const Fixed_1406F39D0& rFixed = pContext->pFixed[nIndex];
    const __m128 tRotation = _mm_loadu_ps(rFixed.tRotation.f);
    const __m128 tPosition = _mm_loadu_ps(rFixed.tPosition.f);
    _mm_storeu_ps(pOut->tPosition.f, tPosition);
    _mm_storeu_ps(pOut->tRotation.f, tRotation);
    return pOut;
}

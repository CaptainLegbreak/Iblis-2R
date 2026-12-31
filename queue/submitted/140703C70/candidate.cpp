#include <emmintrin.h>

// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }

struct Body_1406F1EE0
{
    int nIndex;                             // 0x000
    char aUnk0x004[0xC];                    // 0x004
    __m128 vPosition;                       // 0x010
    char aUnk0x020[0x40];                   // 0x020
    __m128 vRotation;                       // 0x060
    char aUnk0x070[0x128];                  // 0x070
    unsigned short nGeneration;             // 0x198
    char aUnk0x19A[0x12];                   // 0x19A
    unsigned char nKind;                    // 0x1AC
    char aUnk0x1AD[0x13];                   // 0x1AD
};
struct World_1406F1EE0
{
    char aUnk0x000[0x5F8];                  // 0x000
    Body_1406F1EE0* pBodies;                // 0x5F8
    char aUnk0x600[4];                      // 0x600
    int nBodies;                            // 0x604
};
struct Item;
extern Item** g_00000001418A7498;   // 0x00000001418A7498
extern const __m128 g_0000000141577E20;   // 0x0000000141577E20
extern const __m128 g_0000000141577DF0;   // 0x0000000141577DF0

// These three look up a body's handle: the world in the top 16 bits, the generation in the next 16, the index below.
// 0x00000001406F1EE0
static __declspec(noinline) unsigned char sub_00000001406F1EE0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        World_1406F1EE0* pWorld = reinterpret_cast<World_1406F1EE0*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pWorld && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pWorld->nBodies && pWorld->pBodies[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pWorld->pBodies, nIndex).nGeneration)
                return At(pWorld->pBodies, nIndex).nKind;
        }
    }
    return 0xFF;
}
// 0x00000001406F2330
static __declspec(noinline) __m128 sub_00000001406F2330(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        World_1406F1EE0* pWorld = reinterpret_cast<World_1406F1EE0*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pWorld && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pWorld->nBodies && pWorld->pBodies[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pWorld->pBodies, nIndex).nGeneration)
                return At(pWorld->pBodies, nIndex).vPosition;
        }
    }
    return g_0000000141577E20;
}
// 0x00000001406F22C0
static __declspec(noinline) __m128 sub_00000001406F22C0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        World_1406F1EE0* pWorld = reinterpret_cast<World_1406F1EE0*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pWorld && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pWorld->nBodies && pWorld->pBodies[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pWorld->pBodies, nIndex).nGeneration)
                return At(pWorld->pBodies, nIndex).vRotation;
        }
    }
    return g_0000000141577DF0;
}

static const __m128 g_0000000141736620 = { -0.0f, -0.0f, -0.0f, 0.0f };   // 0x0000000141736620
extern const __m128i g_0000000141738B90;   // 0x0000000141738B90
// iblis: differs sign bits of a quaternion product, read here as integers and there as floats
extern const __m128i g_0000000141738B50;   // 0x0000000141738B50
extern const __m128i g_0000000141738B60;   // 0x0000000141738B60

inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
inline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
inline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
inline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }
inline __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
inline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
inline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
inline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
inline __m128 Dot(__m128 a, __m128 b) { return SplatX(DotScalar(a, b)); }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }
inline __m128 Abs(__m128 v)
{
    const __m128i n = _mm_set1_epi32(-1);
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(n, 1)), v);
}
inline __m128 Select(__m128 vMask, const __m128& a, const __m128& b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
// One over each part, and 0 where a part is nearly 0.
inline __m128 Reciprocal(__m128 v)
{
    const __m128 r = _mm_div_ps(_mm_set1_ps(1.0f), v);
    const __m128 vMask = _mm_cmplt_ps(_mm_set1_ps(1.17549435e-35f), Abs(v));
    return Select(vMask, r, g_0000000141577E20);
}
inline __m128 Conjugate(__m128 q) { return _mm_xor_ps(g_0000000141736620, q); }
inline __m128 Cross(const __m128& a, __m128 b)
{
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 MultiplyRotation(__m128 a, __m128 b)
{
    const __m128 x = SplatX(b);
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop of one pass; it splits the block, which sets the order below
    const __m128 y = SplatY(b);
    const __m128 z = SplatZ(b);
    const __m128 w = SplatW(b);
    const __m128 ax = _mm_xor_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(0, 1, 2, 3)), _mm_castsi128_ps(g_0000000141738B90));
    const __m128 az = _mm_xor_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(2, 3, 0, 1)), _mm_castsi128_ps(g_0000000141738B60));
    const __m128 pz = _mm_mul_ps(z, az);
    const __m128 ay = _mm_xor_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(1, 0, 3, 2)), _mm_castsi128_ps(g_0000000141738B50));
    const __m128 pw = _mm_mul_ps(w, a);
    const __m128 py = _mm_mul_ps(ay, y);
    const __m128 px = _mm_mul_ps(ax, x);
    __m128 r = _mm_add_ps(pw, px);
    r = _mm_add_ps(py, r);
    r = _mm_add_ps(pz, r);
    return r;
}
inline __m128 Dot4(__m128 a, const __m128& b)
{
    __m128 t = _mm_mul_ps(a, b);
    t = _mm_add_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_add_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
}
inline __m128 Normalize4(__m128 v)
{
    const __m128 t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(Dot4(v, v)));
    return _mm_mul_ps(_mm_shuffle_ps(t, t, 0), v);
}
inline __m128 RotateBy(const __m128& q, const __m128& v)
{
    const __m128 w = SplatW(q);
    __m128 r = Cross(q, v);
    r = _mm_add_ps(r, _mm_mul_ps(w, v));
    r = Cross(q, r);
    r = _mm_add_ps(r, r);
    return _mm_add_ps(v, r);
}

struct Frame_140703C70
{
    __m128 vPosition;                       // 0x00
    __m128 vRotation;                       // 0x10
    __m128 vScale;                          // 0x20
};
#pragma pack(push, 4)
struct Bone_140703C70
{
    char aUnk0x00[0x30];                    // 0x00
    short nBone;                            // 0x30
    char aUnk0x32[2];                       // 0x32
    unsigned long long nBody;               // 0x34
    char aUnk0x3C[4];                       // 0x3C
};
#pragma pack(pop)
struct Animation_14072BF80;
// The scale of each bone, one after the other at a distance that is not fixed.
struct Scales_140703C70
{
    char aUnk0x00[0x10];                    // 0x00
    char* pData;                            // 0x10
    int nStride;                            // 0x18

    const __m128& Get(int n) const { return *reinterpret_cast<const __m128*>(pData + n * nStride); }
};
struct Attachment_140703C70
{
    char aUnk0x000[0x18];                   // 0x000
    Bone_140703C70* pBones;                 // 0x018
    char aUnk0x020[4];                      // 0x020
    int nBones;                             // 0x024
    char aUnk0x028[0x10];                   // 0x028
    Frame_140703C70* pFrames;               // 0x038
    char aAnimation[0x40];                  // 0x040
    bool bFinal;                            // 0x080
    bool bInWorld;                          // 0x081
    __m128 vOffset;                         // 0x090
    char aUnk0x0A0[0x80];                   // 0x0A0
    bool bOut;                              // 0x120
    char aUnk0x121[0xF];                    // 0x121
    __m128 vPlane;                          // 0x130
    char aUnk0x082[0xE];                    // 0x082

    void Check(__m128 vPosition)
    {
        if (IsLess(SplatW(vPlane), Dot(vPlane, vPosition)))
            bOut = true;
    }
};
void sub_000000014072BF80(Animation_14072BF80* pAnimation, const Scales_140703C70* pScales, const Frame_140703C70* pFrames);   // 0x000000014072BF80

enum { BODY_DYNAMIC = 0 };

struct Id_140703C70 { unsigned long long n; };
struct Id2_140703C70 { unsigned int nIndex; unsigned short nGeneration; unsigned short nWorld; };
inline unsigned long long Raw(Id_140703C70 t) { return t.n; }
inline unsigned long long Raw(Id2_140703C70 t) { return *reinterpret_cast<const unsigned long long*>(&t); }
inline unsigned long long Raw(unsigned long long n) { return n; }
template<class T> inline unsigned char GetKind(T t) { return sub_00000001406F1EE0(Raw(t)); }
template<class T> inline __m128 GetPosition(T t) { return sub_00000001406F2330(Raw(t)); }
template<class T> inline __m128 GetRotation(T t) { return sub_00000001406F22C0(Raw(t)); }
// Takes over where the physics has put the bones of an attachment that it moves, seen from the entity's own frame
// where the attachment asks for that, and has the animation work them in.
// 0x0000000140703C70
void sub_0000000140703C70(Attachment_140703C70* pThis, const Scales_140703C70* pScales, const Frame_140703C70* pEntity)
{
    if (!pThis->bFinal)
        return;
    const int nBones = pThis->nBones;
    if (!nBones)
        return;
    int nOut = 0;
    pThis->bOut = false;
    if (pThis->bInWorld)
    {
        for (int i = 0; i < nBones; ++i)
        {
            const Bone_140703C70& tBone = pThis->pBones[i];
            const Id_140703C70 nBody = *reinterpret_cast<const Id_140703C70*>(&tBone.nBody);
            const short nBone = tBone.nBone;
            if (GetKind(nBody) == BODY_DYNAMIC)
            {
                const __m128 vPosition = Add(GetPosition(nBody), pThis->vOffset);
                const __m128 vRotation = GetRotation(nBody);
                pThis->pFrames[nOut].vRotation = vRotation;
                pThis->pFrames[nOut].vPosition = vPosition;
                pThis->pFrames[nOut].vScale = pScales->Get(nBone);
                ++nOut;
                pThis->Check(vPosition);
            }
        }
    }
    else
    {
        __m128 vBack;
        __m128 vShrink;
        vShrink = Reciprocal(pEntity->vScale);
        vBack = Conjugate(pEntity->vRotation);
        for (int i = 0; i < nBones; ++i)
        {
            const Bone_140703C70& tBone = pThis->pBones[i];
            const Id_140703C70 nBody = *reinterpret_cast<const Id_140703C70*>(&tBone.nBody);
            const short nBone = tBone.nBone;
            if (GetKind(nBody) == BODY_DYNAMIC)
            {
                const __m128 vPosition = GetPosition(nBody);
                
                const __m128 vRotation = GetRotation(nBody);
                
                pThis->pFrames[nOut].vRotation = Normalize4(MultiplyRotation(vBack, vRotation));
                
                __m128 vPart = Sub(vPosition, pEntity->vPosition);
                
                pThis->pFrames[nOut].vPosition = Mul(vShrink, RotateBy(vBack, vPart));
                pThis->pFrames[nOut].vScale = pScales->Get(nBone);
                ++nOut;
                pThis->Check(vPosition);
            }
        }
    }
    sub_000000014072BF80(reinterpret_cast<Animation_14072BF80*>(pThis->aAnimation), pScales, pThis->pFrames);
}

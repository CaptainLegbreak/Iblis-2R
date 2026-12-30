#include <emmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

typedef void* (__thiscall *AllocateFunction_1406FDB70)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_1406FDB70 pfnAllocate = (*(AllocateFunction_1406FDB70**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

extern const __m128 g_0000000141578620;   // 0x0000000141578620
extern const __m128 g_0000000141578630;   // 0x0000000141578630

template<class T> inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline float MinElement(float x, float y, float z) { return Min(x, Min(y, z)); }

inline void Add(__m128& a, __m128 b) { a = _mm_add_ps(b, a); }
// What a hull is made from.
struct HullInput_14072B980
{
    const __m128* pPoints;                  // 0x00
    int nCount;                             // 0x08
    int nMaxVertices;                       // 0x0C
    bool bSimplify;                         // 0x10
};
struct HullFace_14072B980
{
    char aUnk0x00[0x30];                    // 0x00
    __m128 vPoint;                          // 0x30
    char aUnk0x40[0x10];                    // 0x40
};
struct HullVertex_14072B980
{
    char aUnk0x00[0x20];                    // 0x00
    HullVertex_14072B980* pNext;            // 0x20
    char aUnk0x28[0x18];                    // 0x28
    __m128 vPosition;                       // 0x40
};
struct HullBuilder_14072B980
{
    char aUnk0x000[8];                      // 0x000
    HullFace_14072B980* pFaces;             // 0x008
    int nFaces;                             // 0x010
    char aUnk0x014[0x34];                   // 0x014
    HullVertex_14072B980* pVertices;        // 0x048
    char aUnk0x050[0xC30];                  // 0x050
    __m128 vCenter;                         // 0xC80

    void Translate(__m128 v)
    {
        for (int i = 0; i < nFaces; ++i)
            pFaces[i].vPoint = _mm_add_ps(v, pFaces[i].vPoint);

        for (HullVertex_14072B980* p = pVertices; p; p = p->pNext)
            p->vPosition = _mm_add_ps(v, p->vPosition);
        vCenter = _mm_add_ps(v, vCenter);
    }
};
bool sub_000000014072AF60(HullBuilder_14072B980* pBuilder, const __m128* pPoints, int nCount, int nMaxVertices);   // 0x000000014072AF60
bool sub_000000014072A7E0(HullBuilder_14072B980* pBuilder, const __m128* pPoints, int nCount, int nMaxVertices);   // 0x000000014072A7E0

// Builds a hull around points that are first moved to their middle; false when they are too flat.
// 0x000000014072B980
bool sub_000000014072B980(HullBuilder_14072B980* pBuilder, const HullInput_14072B980* pInput)
{
    __m128 vMin = g_0000000141578620;
    __m128 vMax = _mm_xor_ps(_mm_set1_ps(-0.0f), g_0000000141578620);
    for (int i = 0; i < pInput->nCount; ++i)
    {
        vMin = _mm_min_ps(vMin, pInput->pPoints[i]);
        vMax = _mm_max_ps(vMax, pInput->pPoints[i]);
    }
    const __m128 vExtent = _mm_mul_ps(_mm_sub_ps(vMax, vMin), g_0000000141578630);
    const __m128 vMiddle = _mm_mul_ps(_mm_add_ps(vMax, vMin), g_0000000141578630);
    if (MinElement(GetX(vExtent), GetY(vExtent), GetZ(vExtent)) < 0.032808397f)
        return false;
    __m128* const pMoved = static_cast<__m128*>(AllocMemory(pInput->nCount * sizeof(__m128)));
    for (int i = 0; i < pInput->nCount; ++i)
        pMoved[i] = _mm_sub_ps(pInput->pPoints[i], vMiddle);
    const bool bBuilt = pInput->bSimplify ? sub_000000014072AF60(pBuilder, pMoved, pInput->nCount, pInput->nMaxVertices) : sub_000000014072A7E0(pBuilder, pMoved, pInput->nCount, pInput->nMaxVertices);
    FreeMemory(pMoved);
    if (bBuilt)
        pBuilder->Translate(vMiddle);
    return bBuilt;
}

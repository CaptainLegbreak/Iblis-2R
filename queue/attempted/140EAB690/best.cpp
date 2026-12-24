// For each particle, picks the frame by the clamped integer of its sampled frame value and writes the frame's edge
// (corner b - corner a) and corner a, the corners chosen by the flip flags, to all four of its quad vertices.
#include <emmintrin.h>

extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Corners_140EAB690
{
    unsigned int a[4];
};
extern const Corners_140EAB690 g_00000001415E7090[];   // 0x00000001415E7090

template <class T> struct Span_140EAB690
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    T* End() const { return (T*)((char*)pData + (nStride ? nStride * nCount : (unsigned int)sizeof(T))); }
};
template <class T> inline T* Advance_140EAB690(T* p, unsigned int nStride) { return (T*)((char*)p + nStride); }

struct Point_140EAB690
{
    float x, y;
};
struct Frame_140EAB690
{
    Point_140EAB690 aCorner[4];
};
struct Frames_140EAB690
{
    Frame_140EAB690* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
};
struct Ref_140EAB690
{
    unsigned short nStream;
    unsigned short nIndex;
};

struct Layout_140EAB690
{
    char unk0x00[8];
    unsigned char nCorner;                  // 0x08
    unsigned char bFlipX;                   // 0x09
    unsigned char bFlipY;                   // 0x0A
};

inline unsigned int ToIndex_140EAB690(const float* pValue)
{
    __m128 x = _mm_load_ss(pValue);
    const __m128 tInf = _mm_load_ss(&g_0000000141F78F58);
    x = _mm_and_ps(_mm_cmpneq_ss(_mm_and_ps(x, tInf), tInf), x);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    return (unsigned int)_mm_cvttss_si32(x);
}

// 0x0000000140EAB690
void sub_0000000140EAB690(const Layout_140EAB690* pLayout, Span_140EAB690<__m128>* pOut, const Span_140EAB690<const Ref_140EAB690>* pRefs,
                          const Span_140EAB690<const Span_140EAB690<const float>>* pStreams, const Frames_140EAB690* pFrames)
{
    __m128* pTo = pOut->pData;
    unsigned int nStride = pOut->nStride;
    const Corners_140EAB690& tCorners = g_00000001415E7090[pLayout->nCorner + (pLayout->bFlipY ^ pLayout->bFlipX) * 2];
    unsigned int nLast = pFrames->nCount - 1;
    const Ref_140EAB690* pRef = pRefs->pData;
    unsigned int nRefStride = pRefs->nStride;
    const Ref_140EAB690* pEnd = pRefs->End();
    if (pRef >= pEnd)
        return;
    unsigned int nA = tCorners.a[0];
    unsigned int nB = tCorners.a[3];
    do
    {
        const Span_140EAB690<const float>* pStream = Advance_140EAB690(pStreams->pData, pRef->nStream * pStreams->nStride);
        const float* pValue = Advance_140EAB690(pStream->pData, pRef->nIndex * pStream->nStride);
        unsigned int nFrame = ToIndex_140EAB690(pValue);
        if (nLast < nFrame)
            nFrame = nLast;
        pRef = Advance_140EAB690(pRef, nRefStride);
        const Frame_140EAB690& tFrame = pFrames->pData[nFrame];
        const Point_140EAB690& a = tFrame.aCorner[nA];
        const Point_140EAB690& b = tFrame.aCorner[nB];
        __m128 v;
        v.m128_f32[0] = b.x - a.x;
        v.m128_f32[1] = b.y - a.y;
        v.m128_f32[2] = a.x;
        v.m128_f32[3] = a.y;
        pTo[0] = v;
        *Advance_140EAB690(pTo, nStride) = v;
        *Advance_140EAB690(pTo, nStride * 2) = v;
        *Advance_140EAB690(pTo, nStride * 3) = v;
        pTo = Advance_140EAB690(pTo, nStride * 4);
    } while (pRef < pEnd);
}

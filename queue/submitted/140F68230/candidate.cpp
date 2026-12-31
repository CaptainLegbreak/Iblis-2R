#include <string.h>
#include <emmintrin.h>
struct Vector3_140FF0160
{
    float x, y, z;
};
struct Range_140F60B60 { float fMin; float fMax; };
struct Range_140F60B80
{
    float fMin;                                 // 0x00
    float fMax;                                 // 0x04
};
struct Span_140F60B80
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08

    Span_140F60B80() {}
    Span_140F60B80(float* p, unsigned int n) : pData(p), nCount(n) {}
};
struct Span_140F61220
{
    char* pData;                 // 0x00
    unsigned int nCount;         // 0x08
    unsigned int nStride;        // 0x0C

    Span_140F61220() {}
    Span_140F61220(char* p, unsigned int n, unsigned int nStep) : pData(p), nCount(n), nStride(nStep) {}
};
struct Curve
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Sample(const Span_140F60B80& tTimes, const Span_140F61220& tOut);   // 0x18
};
struct Vec2
{
    float x, y;
};
struct Record
{
    void* a;                    // 0x00
    void* b;                    // 0x08
    void* c;                    // 0x10
    Vec2 position;              // 0x18
};
struct Records
{
    Record* data;               // 0x00
    unsigned int count;         // 0x08

    bool Empty() const { return data == nullptr || count == 0; }
};
struct Owner
{
    char prefix[0x18];
    Records tRecords;           // 0x18
};
// Two callees with their verified bodies: the original keeps in registers what they leave alone.
// 0x0000000140F609C0
static __declspec(noinline) bool sub_0000000140F609C0(Owner* self, unsigned index, void** a, void** b, void** c, Vec2* out, unsigned flags)
{
    const Records& tRecords = self->tRecords;
    Record* const data = tRecords.data;
    const unsigned int count = tRecords.count;
    if (!tRecords.Empty())
    {
        const bool hasA = (flags & 1) != 0;
        const bool hasB = ((flags >> 1) & 1) != 0;
        const bool hasC = ((flags >> 2) & 1) != 0;
        const unsigned int n = count - 1 < index ? count - 1 : index;
        void* const av = hasA ? data[n].a : nullptr;
        void* const bv = hasB ? data[n].b : nullptr;
        void* const cv = hasC ? data[n].c : nullptr;
        *a = av;
        *b = bv;
        *c = cv;
        *out = data[n].position;
        return av || bv || cv;
    }
    *a = nullptr;
    *b = nullptr;
    *c = nullptr;
    *out = Vec2{0, 0};
    return false;
}
float sub_0000000140F60B60(const Range_140F60B60* pRange, float fT);   // 0x0000000140F60B60
// 0x0000000140F60B80
static __declspec(noinline) void sub_0000000140F60B80(const Range_140F60B80* pRange, const Span_140F60B80* pIn, const Span_140F60B80* pOut)
{
    const Span_140F60B80& tOut = *pOut;
    const float fMin = pRange->fMin;
    const float fSpan = pRange->fMax - fMin;
    const __m128 vSpan = _mm_set1_ps(fSpan);
    const __m128 vMin = _mm_set1_ps(fMin);
    const float* pSrc = pIn->pData;
    float* pDst = tOut.pData;
    float* pEnd = pDst + pIn->nCount;
    for (; pDst <= pEnd - 4; pDst += 4, pSrc += 4)
        _mm_storeu_ps(pDst, _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(pSrc), vSpan), vMin));
    for (; pDst < pEnd; ++pDst, ++pSrc)
        _mm_store_ss(pDst, _mm_set_ss(fSpan * *pSrc + fMin));
}
void sub_0000000140F61050(Span_140F61220* pSpan, unsigned int nFlags, const Owner* pPose);   // 0x0000000140F61050
void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0
extern Vector3_140FF0160 g_0000000141C490E0;   // 0x0000000141C490E0

inline unsigned int Bits(float f) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
inline bool IsFinite(float f)
{
    return Bits(f) != 0x7F800000 && Bits(f) != 0xFF800000 && !((Bits(f) & 0x7FFFFFFF) > 0x7F800000);
}
// The values as one run, when they lie side by side.
__forceinline Span_140F60B80 Flat(const Span_140F61220& t)
{
    if ((t.nStride == sizeof(float)) | (t.nCount == 1))
        return Span_140F60B80((float*)t.pData, t.nCount);
    return Span_140F60B80(nullptr, 0);
}

// Samples one of the three curves of an entry for every time given, 128 at a time, and moves the results into the wanted space. When the
// times have no run of their own, one sample is taken and repeated. Without a curve the output is zero.
// 0x0000000140F68230
void sub_0000000140F68230(const Span_140F61220* pOut, const Span_140F61220* pTimes, unsigned int nEntry, Owner* pOwner, int nCurve, unsigned int nWanted, unsigned int nSpace)
{
    void* aCurves[3] = { };
    float aRange[2] = { 0.0f, 0.0f };
    Span_140F60B80 tTimes = Flat(*pTimes);
    Span_140F61220 tOut = *pOut;
    bool bOne = false;
    bool bDone = false;
    if (sub_0000000140F609C0(pOwner, nEntry, &aCurves[0], &aCurves[1], &aCurves[2], (Vec2*)aRange, nWanted))
    {
        Curve* pCurve = (Curve*)aCurves[nCurve];
        if (tTimes.pData && tTimes.nCount)
        {
            const unsigned int nCount = tTimes.nCount;
            // Held in a struct and read through references: the original computes it in the register that keeps it.
            struct Held
            {
                float f;
            } tHeld;
            tHeld.f = aRange[1] - aRange[0];
            float& rHeld = tHeld.f;
            const float fCopy = rHeld;
            const float& fSpan = fCopy;
            bDone = true;
            for (unsigned int i = 0; i < nCount; i += 128)
            {
                const unsigned int nHere = nCount - i < 128 ? nCount - i : 128;
                float aScaled[128];
                const Span_140F61220 tPart(pOut->pData + i * pOut->nStride, nHere, pOut->nStride);
                Span_140F60B80 tHere(tTimes.pData + i, nHere);
                if (IsFinite(fSpan))
                {
                    const Span_140F60B80 tScaled(aScaled, nHere);
                    sub_0000000140F60B80((const Range_140F60B80*)aRange, &tHere, &tScaled);
                    tHere = Span_140F60B80(tScaled.pData, tScaled.nCount);
                }
                bDone &= pCurve->Sample(tHere, tPart);
            }
        }
        else
        {
            float fTime = sub_0000000140F60B60((const Range_140F60B60*)aRange, *(const float*)pTimes->pData);
            tTimes = Span_140F60B80(&fTime, 1);
            tOut = Span_140F61220(tOut.pData, 1, tOut.nStride);
            bDone = pCurve->Sample(tTimes, tOut);
            bOne = true;
        }
    }
    if (!bDone)
    {
        if (nCurve != 2)
        {
            const unsigned int nBytes = tOut.nCount * tOut.nStride;
            memset(tOut.pData, 0, nBytes > 12 ? nBytes : 12);
        }
        else
            sub_00000001407949C0((unsigned int*)tOut.pData, (const unsigned int*)&g_0000000141C490E0, tOut.nCount);
    }
    sub_0000000140F61050(&tOut, nSpace, pOwner);
    if (bOne)
        sub_00000001407949C0((unsigned int*)(pOut->pData + pOut->nStride), (const unsigned int*)pOut->pData, pOut->nCount - 1);
}

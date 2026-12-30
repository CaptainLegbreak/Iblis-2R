#include <xmmintrin.h>

// Steps through elements that lie a stride apart.
template <class T>
struct StridedIterator
{
    T* p;                                   // 0x00
    unsigned int nStride;                   // 0x08

    StridedIterator(T* pFirst, unsigned int n) : p(pFirst), nStride(n) {}
    void Next() { p = reinterpret_cast<T*>(const_cast<char*>(reinterpret_cast<const char*>(p)) + nStride); }
};
template <class T>
struct StridedView
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    StridedIterator<T> Begin() const { return StridedIterator<T>(pData, nStride); }
    T* End() const { return reinterpret_cast<T*>(reinterpret_cast<unsigned long long>(pData) + nStride * nCount); }
    bool IsEmpty() const { return !pData || nCount == 0; }
};
struct Float2
{
    float x;
    float y;
};
// What the corners of a set of billboards are built from.
struct Billboards_140EAAF80
{
    StridedView<__m128> tCorners;           // 0x00: four for each particle
    char pad10[0x30];
    StridedView<const __m128> tPositions;   // 0x40
    char pad50[0x20];
    StridedView<const float> tSizes;        // 0x70
    StridedView<const Float2> tSizes2;      // 0x80
    char pad90[0x10];
    StridedView<const unsigned char> tEnabled;   // 0xA0
    float fScaleX;                          // 0xB0
    float fScaleY;                          // 0xB4
};
struct Axes_140EAAF80
{
    __m128 vRight;                          // 0x00
    __m128 vUp;                             // 0x10
};

// From a square's middle to two of its corners, for a size of one.
struct Diagonals_140EAAF80
{
    __m128 vSum;                            // 0x00
    __m128 vDifference;                     // 0x10
};

inline __m128 Splat(float f) { return _mm_set1_ps(f); }

inline void WriteCorners(StridedIterator<__m128>& t, const __m128& vPosition, const __m128& vSum, const __m128& vDifference)
{
    _mm_storeu_ps(reinterpret_cast<float*>(t.p), _mm_sub_ps(vPosition, vSum));
    t.Next();
    _mm_storeu_ps(reinterpret_cast<float*>(t.p), _mm_add_ps(vPosition, vDifference));
    t.Next();
    _mm_storeu_ps(reinterpret_cast<float*>(t.p), _mm_add_ps(vPosition, vSum));
    t.Next();
    _mm_storeu_ps(reinterpret_cast<float*>(t.p), _mm_sub_ps(vPosition, vDifference));
    t.Next();
}

// Writes the four corners of each enabled particle that faces the view, one size or two for each.
// 0x0000000140EAAF80
void sub_0000000140EAAF80(const Axes_140EAAF80& tAxes, const Billboards_140EAAF80& tJob)
{
    StridedIterator<__m128> tCorner = tJob.tCorners.Begin();
    __m128* const pEnd = tJob.tCorners.End();
    StridedIterator<const __m128> tPosition = tJob.tPositions.Begin();
    const unsigned char nOn = 0xFF;
    StridedIterator<const unsigned char> tEnabled = !tJob.tEnabled.IsEmpty() ? tJob.tEnabled.Begin() : StridedIterator<const unsigned char>(&nOn, 0);
    const __m128 vRight = _mm_mul_ps(Splat(tJob.fScaleX), _mm_loadu_ps(&tAxes.vRight.m128_f32[0]));
    const __m128 vUp = _mm_mul_ps(Splat(tJob.fScaleY), _mm_loadu_ps(&tAxes.vUp.m128_f32[0]));
    if (!tJob.tSizes2.IsEmpty())
    {
        StridedIterator<const Float2> tSize = tJob.tSizes2.Begin();
        while (tCorner.p < pEnd)
        {
            if (*tEnabled.p)
            {
                const __m128 vX = _mm_mul_ps(Splat(tSize.p->x), vRight);
                const __m128 vY = _mm_mul_ps(Splat(tSize.p->y), vUp);
                const __m128 vSum = _mm_add_ps(vY, vX);
                const __m128 vDifference = _mm_sub_ps(vX, vY);
                WriteCorners(tCorner, _mm_loadu_ps(reinterpret_cast<const float*>(tPosition.p)), vSum, vDifference);
            }
            tEnabled.Next();
            tPosition.Next();
            tSize.Next();
        }
    }
    else
    {
        StridedIterator<const float> tSize = tJob.tSizes.Begin();
        const Diagonals_140EAAF80 tDiagonals = { _mm_add_ps(vUp, vRight), _mm_sub_ps(vRight, vUp) };
        while (tCorner.p < pEnd)
        {
            if (*tEnabled.p)
            {
                const __m128 vSize = Splat(*tSize.p);
                const Diagonals_140EAAF80 t = tDiagonals;
                const __m128 vSum = _mm_mul_ps(t.vSum, vSize);
                const __m128 vDifference = _mm_mul_ps(t.vDifference, vSize);
                WriteCorners(tCorner, _mm_loadu_ps(reinterpret_cast<const float*>(tPosition.p)), vSum, vDifference);
            }
            tEnabled.Next();
            tPosition.Next();
            tSize.Next();
        }
    }
}

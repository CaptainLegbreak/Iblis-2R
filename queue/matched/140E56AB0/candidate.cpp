#include <emmintrin.h>
extern float g_0000000141F78F58;   // 0x0000000141F78F58
extern float g_0000000142531E90;   // 0x0000000142531E90

struct Vector3_140E56AB0
{
    float a[3];

    __forceinline Vector3_140E56AB0 operator-(const Vector3_140E56AB0& t) const
    {
        Vector3_140E56AB0 vResult;
        for (int i = 0; i < 3; ++i)
            vResult.a[i] = a[i] - t.a[i];
        return vResult;
    }
    __forceinline float Dot(const Vector3_140E56AB0& t) const
    {
        float fSum = 0.0f;
        for (int i = 0; i < 3; ++i)
            fSum += a[i] * t.a[i];
        return fSum;
    }
};
struct Box_140E56AB0
{
    Vector3_140E56AB0 aEnds[2];             // 0x00

    __forceinline Vector3_140E56AB0 Corner(unsigned int n) const
    {
        Vector3_140E56AB0 v;
        for (int i = 0; i < 3; ++i)
        {
            v.a[i] = aEnds[n & 1].a[i];
            n >>= 1;
        }
        return v;
    }
};
__forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline int MaxI(int a, int b) { return a > b ? a : b; }

// Works out how many slices, at least fMinStep apart, the box takes along an axis, up to nMaxSlices, and the distance between them.
// 0x0000000140E56AB0
void sub_0000000140E56AB0(unsigned int nMaxSlices, float fMinStep, const Box_140E56AB0* pBox, const Vector3_140E56AB0* pOrigin,
                          const Vector3_140E56AB0* pAxis, unsigned int* pSlices, float* pStep)
{
    const Vector3_140E56AB0& vOrigin = *pOrigin;
    const Vector3_140E56AB0& vAxis = *pAxis;
    float fMin = g_0000000141F78F58;
    float fMax = g_0000000142531E90;
    for (unsigned int i = 0; i < 8; ++i)
    {
        const float f = (vOrigin - pBox->Corner(i)).Dot(vAxis);
        fMax = Max(fMax, f);
        fMin = Min(fMin, f);
    }
    const float fLength = fMax - fMin;
    *pSlices = nMaxSlices;
    *pStep = fLength / nMaxSlices;
    if (fMinStep > 0.0f)
    {
        const int nWanted = MaxI(1, (int)(fLength / fMinStep));
        if ((unsigned int)nWanted < nMaxSlices)
        {
            *pStep = fMinStep;
            *pSlices = nWanted;
        }
    }
}

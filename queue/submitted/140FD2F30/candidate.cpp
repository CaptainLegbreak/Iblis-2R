struct Random_140FD2F30;
struct Points_140FD2F30
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Points_140FD2F30() {}
    Points_140FD2F30(float* p, unsigned int n, unsigned int m) : pData(p), nCount(n), nStride(m) {}
    bool Empty() const { return !pData || !nCount; }
};
struct Output_140FD2F30
{
    char a00[0x8];
    Points_140FD2F30 tPositions;            // 0x08
    Points_140FD2F30 tNormals;              // 0x18
    char a28[0x60];
    Random_140FD2F30* pRandom;              // 0x88
};
struct Sphere_140FD2F30
{
    char a00[0x60];
    float fRadius;                          // 0x60
    float fInnerRadius;                     // 0x64

    bool sub_0000000140FD2F30(Output_140FD2F30& tOut);   // 0x0000000140FD2F30
};
void sub_0000000140FD94A0(float* pOut, float fRadius, float fInnerRadius, unsigned int nStride, unsigned int nCount, const float* pWeights, Random_140FD2F30* pRandom, float fInnerPart, bool bInverted);   // 0x0000000140FD94A0
void sub_0000000140FD9910(float* pOut, float fRadius, float fInnerRadius, unsigned int nStride, unsigned int nCount, const float* pWeights, Random_140FD2F30* pRandom, float fInnerPart, bool bInverted);   // 0x0000000140FD9910
void sub_0000000140FD7090(float* pOut, float fRadius, float fInnerRadius, unsigned int nStride, unsigned int nCount, const float* pWeights, Random_140FD2F30* pRandom, float fInnerPart, bool bInverted);   // 0x0000000140FD7090
void sub_0000000140FD76C0(float* pOut, float fRadius, float fInnerRadius, unsigned int nStride, unsigned int nCount, const float* pWeights, Random_140FD2F30* pRandom, float fInnerPart, bool bInverted);   // 0x0000000140FD76C0

inline float SphereArea(float r) { return 4.0f * 3.14159265f * r * r; }

// Fills a span with points on a sphere, or on its two faces when it is hollow.
__forceinline void SampleSphere(float fRadius, float fInnerRadius, const Points_140FD2F30& tIn, const float* pWeights, Random_140FD2F30* pRandom, bool bInverted)
{
    const Points_140FD2F30 tOut = tIn;   // the span is copied into the helper first
    if (tOut.Empty())
        return;
    const unsigned int nStride = tOut.nStride;
    const float fInner = SphereArea(fInnerRadius);
    const float fPart = fInner / (SphereArea(fRadius) + fInner);
    if (fInnerRadius > 0.0f)
    {
        if (nStride == 12)
            sub_0000000140FD94A0(tOut.pData, fRadius, fInnerRadius, nStride, tOut.nCount, pWeights, pRandom, fPart, bInverted);
        else
            sub_0000000140FD9910(tOut.pData, fRadius, fInnerRadius, nStride, tOut.nCount, pWeights, pRandom, fPart, bInverted);
    }
    else
    {
        if (nStride == 12)
            sub_0000000140FD7090(tOut.pData, fRadius, 0.0f, nStride, tOut.nCount, pWeights, pRandom, 0.0f, bInverted);
        else
            sub_0000000140FD76C0(tOut.pData, fRadius, 0.0f, nStride, tOut.nCount, pWeights, pRandom, 0.0f, bInverted);
    }
}

// Fills the positions of a sphere shape, then the unit normals.
// 0x0000000140FD2F30
bool Sphere_140FD2F30::sub_0000000140FD2F30(Output_140FD2F30& tOut)
{
    Random_140FD2F30* const pRandom = tOut.pRandom;
    SampleSphere(fRadius, fRadius <= fInnerRadius ? 0.0f : fInnerRadius, tOut.tPositions, nullptr, pRandom, false);
    SampleSphere(1.0f, 0.0f, tOut.tNormals, nullptr, pRandom, false);
    return true;
}

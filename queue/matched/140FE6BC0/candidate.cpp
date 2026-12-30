struct View
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0c
};
struct Sources
{
    void* p00;                              // 0x00
    View tFirst;                            // 0x08
    View tSecond;                           // 0x18
};
struct Shape;
void sub_0000000140FE7160(const void* pData, float fRadius, float fHeight, float fThickness, unsigned int nStride, unsigned int nCount, void* pFirst, void* pSecond, bool bSecond, bool bUnknown);   // 0x0000000140FE7160
void sub_0000000140FE7760(const void* pData, float fRadius, float fHeight, float fThickness, unsigned int nStride, unsigned int nCount, void* pFirst, void* pSecond, bool bSecond, bool bUnknown);   // 0x0000000140FE7760
void sub_0000000140FE7DA0(const void* pData, float fRadius, float fHeight, float fThickness, unsigned int nStride, unsigned int nCount, void* pFirst, void* pSecond, bool bSecond, bool bUnknown);   // 0x0000000140FE7DA0
void sub_0000000140FE8220(const void* pData, float fRadius, float fHeight, float fThickness, unsigned int nStride, unsigned int nCount, void* pFirst, void* pSecond, bool bSecond, bool bUnknown);   // 0x0000000140FE8220
struct Shape
{
    char a00[0x60];
    float fRadius;                          // 0x60
    float fHeight;                          // 0x64
    float fThickness;                       // 0x68

    static __forceinline void Sample(const View& tView, float fRadius, float fHeight, float fThickness, bool bSecond, void* pOut)
    {
        const unsigned int nCount = tView.nCount;
        const unsigned int nStride = tView.nStride;
        if (!nCount)
            return;
        if (fThickness > 0.0f)
        {
            if (nStride == 12)
                sub_0000000140FE7160(tView.pData, fRadius, fHeight, fThickness, nStride, nCount, pOut, nullptr, bSecond, false);
            else
                sub_0000000140FE7760(tView.pData, fRadius, fHeight, fThickness, nStride, nCount, pOut, nullptr, bSecond, false);
        }
        else
        {
            if (nStride == 12)
                sub_0000000140FE7DA0(tView.pData, fRadius, fHeight, 0.0f, nStride, nCount, pOut, nullptr, bSecond, false);
            else
                sub_0000000140FE8220(tView.pData, fRadius, fHeight, 0.0f, nStride, nCount, pOut, nullptr, bSecond, false);
        }
    }
    void sub_0000000140FE6BC0(const Sources* pSources, void* pUnused, void* pOut) const;
};

// Samples the shape for the first set of positions and then for the second.
// 0x0000000140FE6BC0
void Shape::sub_0000000140FE6BC0(const Sources* pSources, void* pUnused, void* pOut) const
{
    const View tFirst = pSources->tFirst;
    const View tSecond = pSources->tSecond;
    const float fR = fRadius;
    const float fH = fHeight;
    const float fT = fThickness;
    Sample(tFirst, fR, fH, fT, false, pOut);
    Sample(tSecond, fR, fH, fT, true, pOut);
}

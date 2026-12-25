struct Vec3
{
    float x, y, z;
};
extern Vec3 g_0000000141C48F70;   // 0x0000000141C48F70

// A stream of values with room between them.
template <class T>
struct Stream_140E56940
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline const T& operator[](unsigned int n) const { return *reinterpret_cast<const T*>(pData + n * nStride); }
};
template <class T>
struct Span_140E56940
{
    const T* pData;                         // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline const T& operator[](unsigned int n) const { return pData[n]; }
};

// The position of a living particle by its number among all pages.
__forceinline const Vec3& Find_140E56940(unsigned int nParticle, const Span_140E56940<Stream_140E56940<Vec3> >& tPositions,
                                                      const Span_140E56940<Stream_140E56940<bool> >& tEnabled, const Span_140E56940<unsigned int>& tCounts)
{
    for (unsigned int nPage = 0; nPage < tCounts.nCount; ++nPage)
    {
        const unsigned int nCount = tCounts[nPage];
        if (nParticle < nCount)
        {
            const Stream_140E56940<Vec3>& tPage = tPositions[nPage];
            if (tPage.nCount == nCount)
                return tPage[nParticle];
            const Stream_140E56940<bool>& tFlags = tEnabled[nPage];
            unsigned int nAt = ~0u;
            ++nParticle;
            while (nParticle)
            {
                ++nAt;
                if (tFlags[nAt])
                    --nParticle;
            }
            return tPage[nAt];
        }
        nParticle -= nCount;
    }
    return g_0000000141C48F70;
}

// The position of the particle that a vertex belongs to, where the first nQuads particles have four vertices each and the rest six.
// 0x0000000140E56940
const Vec3& sub_0000000140E56940(unsigned int nVertex, unsigned int nQuads, unsigned int nPerParticle,
                                              const Span_140E56940<Stream_140E56940<Vec3> >& tPositions,
                                              const Span_140E56940<Stream_140E56940<bool> >& tEnabled, const Span_140E56940<unsigned int>& tCounts)
{
    if (nPerParticle == 1)
        return Find_140E56940(nVertex, tPositions, tEnabled, tCounts);
    const unsigned int nParticle = nVertex < nQuads * 4 ? nVertex / 4 : (nVertex - nQuads * 4) / 6 + nQuads;
    return Find_140E56940(nParticle, tPositions, tEnabled, tCounts);
}

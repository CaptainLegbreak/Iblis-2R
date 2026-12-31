// A run of values with the distance between them in bytes; a distance of 0 repeats one value.
struct View
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    View(char* p, unsigned int nValues, unsigned int nDistance) : pData(p), nCount(nValues), nStride(nDistance) {}
    View(const View& t, unsigned int nFirst, unsigned int nLast) : pData(t.pData + (unsigned int)(t.nStride * nFirst)), nCount(nLast - nFirst), nStride(t.nStride) {}
    View(const View& t) = default;
};
struct Entry
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Sample(const View& tOut, const View& tPositions, const View& tNormals);   // 0x18
};
struct Id
{
    unsigned int nValue;
};
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback();            // 0x08
    char unk0x08[0x20];
    Id tField;                              // 0x28
    char unk0x2C[0xC];
    bool b38;                               // 0x38
    bool b39;                               // 0x39
    bool b3A;                               // 0x3A
};
struct IdSpan
{
    const Id* pData;                        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Pages
{
    char unk0x00[8];
    void* pContext;                         // 0x08
    char unk0x10[8];
    IdSpan tIds;                            // 0x18
};
struct Stream
{
    char unk0x00[8];
    Pages* pPages;                          // 0x08
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
Entry* sub_0000000140F67E30(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140F67E30
void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0
struct Vector3_140FF0160
{
    float x, y, z;
};
extern Vector3_140FF0160 g_0000000141C490E0;   // 0x0000000141C490E0
__forceinline bool SampleTo(const View& tOut, const View& tPositions, const View& tNormals, unsigned int nFirst, unsigned int nLast, Entry* pSampler)
{
    const View tOutCut(tOut, nFirst, nLast);
    const View tNormalsCut(tNormals, nFirst, nLast);
    const View tPositionsCut(tPositions, nFirst, nLast);
    pSampler->Sample(tOutCut, tPositionsCut, tNormalsCut);
    return true;
}
inline void Fill(const View& tTo) { sub_00000001407949C0((unsigned int*)tTo.pData, (const unsigned int*)&g_0000000141C490E0, tTo.nCount); }
inline unsigned int GetFlags(const Provider* p)
{
    unsigned int n = 0;
    if (p->b39)
        n |= 1;
    if (p->b38)
        n |= 2;
    if (p->b3A)
        n |= 4;
    return n;
}

// Fills the output from the samplers that the points name by their ids; neighbours with the same sampler go to it in one call. Points
// without one, and providers with nothing switched on, give zero.
// 0x0000000140F60200
void sub_0000000140F60200(const View& tOut, Provider* pProvider, const View& tPositions, const View& tNormals, const Stream* pStream)
{
    const Pages* pPages = pStream ? pStream->pPages : nullptr;
    const unsigned int nFlags = GetFlags(pProvider);
    if (nFlags)
    {
        const Id tField = pProvider->tField;
        if (tField.nValue != g_0000000141C48F60 && (pStream || pPages))
        {
            const unsigned int nCount = tOut.nCount;
            const IdSpan tIds = pPages->tIds;
            void* pContext = pPages->pContext;
            Id tCurrent = tIds.pData[0];
            unsigned int nStart = 0;
            Entry* pCurrent = sub_0000000140F67E30(pProvider, pContext, tCurrent.nValue, tField.nValue);
            for (unsigned int i = 1; i < nCount; ++i)
            {
                const Id tId = tIds.pData[i];
                if (tId.nValue == tCurrent.nValue)
                    continue;
                Entry* pNext = sub_0000000140F67E30(pProvider, pContext, tId.nValue, tField.nValue);
                if (pNext == pCurrent)
                    continue;
                if (!pCurrent || !SampleTo(tOut, tPositions, tNormals, nStart, i, pCurrent))
                    Fill(View(tOut, nStart, i));
                pCurrent = pNext;
                nStart = i;
                tCurrent = tId;
            }
            if (nStart != nCount)
            {
                if (!pCurrent || !SampleTo(tOut, tPositions, tNormals, nStart, nCount, pCurrent))
                    Fill(View(tOut, nStart, nCount));
            }
        }
        else
        {
            Entry* pSampler = pProvider->Fallback();
            const unsigned int nCount = tOut.nCount;
            if (!pSampler || !SampleTo(tOut, tPositions, tNormals, 0, nCount, pSampler))
                Fill(View(tOut, 0, nCount));
        }
    }
    else
        Fill(tOut);
}

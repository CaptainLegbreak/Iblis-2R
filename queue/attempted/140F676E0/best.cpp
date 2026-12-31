// A run of values with the distance between them in bytes; a distance of 0 repeats one value.
inline char* Advance(char* p, const unsigned int& n, const unsigned int& m)
{
    return p + (unsigned int)(n * m);
}
struct View_140F67DA0
{
    char* pData;          // 0x00
    unsigned int nCount;  // 0x08
    unsigned int nStride; // 0x0C

    View_140F67DA0(char* p, unsigned int nValues, unsigned int nDistance) : pData(p), nCount(nValues), nStride(nDistance)
    {
    }
    View_140F67DA0(const View_140F67DA0& t, unsigned int nFirst, unsigned int nLast)
        : pData(Advance(t.pData, t.nStride, nFirst)), nCount(nLast - nFirst), nStride(t.nStride)
    {
    }
    View_140F67DA0(const View_140F67DA0& t) = default;
    static char* Advance2(const View_140F67DA0& t, const unsigned int& n)
    {
        const unsigned int nOffset = n * t.nStride;
        return t.pData + nOffset;
    }
    char* At(unsigned int n) const
    {
        return pData + (unsigned int)(nStride * n);
    }
};
struct Entry
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Sample(const View_140F67DA0& tOut, const View_140F67DA0& tPositions, const View_140F67DA0& tThird,
                        const View_140F67DA0& tFourth, unsigned int nFlags); // 0x20
};
struct Id
{
    unsigned int nValue;
};
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback(); // 0x08
    char unk0x08[0x20];
    Id tField; // 0x28
    char unk0x2C[0xC];
    bool b38; // 0x38
    bool b39; // 0x39
    bool b3A; // 0x3A
};
struct IdSpan
{
    const Id* pData;     // 0x00
    unsigned int nCount; // 0x08
};
struct Pages
{
    char unk0x00[8];
    void* pContext; // 0x08
    char unk0x10[8];
    IdSpan tIds; // 0x18
};
struct Stream
{
    char unk0x00[8];
    Pages* pPages; // 0x08
};
extern int g_0000000141C48F60;                                                                           // 0x0000000141C48F60
Entry* sub_0000000140F67E30(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond); // 0x0000000140F67E30
void sub_0000000140F67DA0(View_140F67DA0* pDest, const View_140F67DA0* pSource);                         // 0x0000000140F67DA0
// nFourth: no caller sets r9 for it and the callee doesn't read it; the copy that the link inlined below stores 0 for it.
bool sub_0000000140F5F230(const View_140F67DA0* pOut, const View_140F67DA0* pPositions, const View_140F67DA0* pThird, int nFourth,
                          unsigned int nFlags, unsigned int nFirst, unsigned int nLast, Entry* pSampler); // 0x0000000140F5F230
// iblis: differs the same views and sampler, under the names this unit has for them

inline bool SampleTo(const View_140F67DA0& tOut, const View_140F67DA0& tPositions, const View_140F67DA0& tThird, int nFourth,
                     unsigned int nFlags, unsigned int nFirst, unsigned int nLast, Entry* pSampler)
{
    const View_140F67DA0 tOutCut(tOut, nFirst, nLast);
    const View_140F67DA0 tPositionsCut(tPositions, nFirst, nLast);
    const View_140F67DA0 tFourthCut((char*)&nFourth, nLast - nFirst, 0);
    const View_140F67DA0 tThirdCut(tThird, nFirst, nLast);
    pSampler->Sample(tOutCut, tPositionsCut, tThirdCut, tFourthCut, nFlags);
    return true;
}
inline void Copy(const View_140F67DA0& tTo, const View_140F67DA0& tFrom)
{
    sub_0000000140F67DA0(const_cast<View_140F67DA0*>(&tTo), &tFrom);
}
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
// without one get their position. The flags are the provider's, as far as this function wants them.
// 0x0000000140F676E0
void sub_0000000140F676E0(const View_140F67DA0& tOut, Provider* pProvider, const View_140F67DA0& tPositions,
                          const View_140F67DA0& tThird, const Stream* pStream)
{
    if (tOut.nStride != 12 && tOut.nCount != 1)
        return;
    const Pages* pPages = pStream ? pStream->pPages : nullptr;
    unsigned int nFlags = GetFlags(pProvider);
    nFlags &= 4;
    const View_140F67DA0 tDefault = tPositions;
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
            if (!pCurrent || !sub_0000000140F5F230(&tOut, &tPositions, &tThird, 0, nFlags, nStart, i, pCurrent))
                Copy(View_140F67DA0(tOut, nStart, i), View_140F67DA0(tDefault, nStart, i));
            pCurrent = pNext;
            nStart = i;
            tCurrent = tId;
        }
        if (nStart != nCount)
        {
            if (pCurrent)
                SampleTo(tOut, tPositions, tThird, 0, nFlags, nStart, nCount, pCurrent);
            else
                Copy(View_140F67DA0(tOut, nStart, nCount), View_140F67DA0(tDefault, nStart, nCount));
        }
    }
    else
    {
        Entry* pSampler = pProvider->Fallback();
        const unsigned int nCount = tOut.nCount;
        if (!pSampler || !sub_0000000140F5F230(&tOut, &tPositions, &tThird, 0, nFlags, 0, nCount, pSampler))
            Copy(View_140F67DA0(tOut, 0, nCount), View_140F67DA0(tDefault, 0, nCount));
    }
}

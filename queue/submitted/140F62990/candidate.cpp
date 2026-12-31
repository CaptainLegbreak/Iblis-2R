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
    virtual void Slot3();
    virtual void Sample(const View& tOut, const View& tPositions, const View& tThird, const View& tFourth, unsigned int nFlags);   // 0x20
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
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
struct Row_140E844A0
{
    float x;
    float y;
    float z;
    float w;
};
extern Row_140E844A0 g_0000000141C37880[];   // 0x0000000141C37880
extern "C" double fabs(double);
#pragma intrinsic(fabs)
struct Vec3
{
    float a[3];

    Vec3() {}
    Vec3(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3(const Vec3& t) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; }
    Vec3& operator=(const Vec3& t) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; return *this; }
};
struct alignas(16) Vec4
{
    float a[4];

    Vec4() {}
    Vec4(const Vec3& t, float fW) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; a[3] = fW; }
    Vec3 xyz() const { return Vec3(a[0], a[1], a[2]); }
};
// The two solved bodies stand here so that the compiler knows which registers they leave alone, as the link did.
// 0x00000001400AFBD0
static __declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}

// One way of sampling, for all the cuts of a run.
struct Way
{
    unsigned int nFlags;
    const View& tOut;
    const Vec4& tAxis;

    __forceinline bool Run(const View& tPositions, const View& tNormals, unsigned int nFirst, unsigned int nLast, Entry* pSampler) const
    {
        const View tOutCut(tOut, nFirst, nLast);
        const View tAxisCut((char*)&tAxis, nLast - nFirst, 0);
        const View tNormalsCut(tNormals, nFirst, nLast);
        const View tPositionsCut(tPositions, nFirst, nLast);
        pSampler->Sample(tOutCut, tAxisCut, tPositionsCut, tNormalsCut, nFlags);
        return true;
    }
};
inline void Fill(const View& tTo, const Vec3& tValue) { sub_00000001407949C0((unsigned int*)tTo.pData, (const unsigned int*)&tValue, tTo.nCount); }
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

// The absolute values of one row of the table of axes.
inline Vec3 AbsoluteRow(const float* pTable, long long nFirst)
{
    const float fX = sub_00000001400AFBD0(pTable[nFirst]);
    const float fY = sub_00000001400AFBD0(pTable[nFirst + 1]);
    const float fZ = sub_00000001400AFBD0(pTable[nFirst + 2]);
    return Vec3(fX, fY, fZ);
}

// Fills the output along one fixed axis from the samplers that the points name by their ids; neighbours with the same sampler go to it in one
// call. Points without one get the axis itself.
// 0x0000000140F62990
void sub_0000000140F62990(const View& tOut, Provider* pProvider, const View& tPositions, const View& tNormals, const Stream* pStream)
{
    if (tOut.nStride != 12 && tOut.nCount != 1)
        return;
    const Pages* pPages = pStream ? pStream->pPages : nullptr;
    const Vec3 tMade = AbsoluteRow(&g_0000000141C37880[0].x, (long long)g_0000000141E75CBC << 2);
    unsigned int nFlags = GetFlags(pProvider);
    nFlags &= 2;
    const Vec4 tAxis4(tMade, 0.0f);
    {
        const Vec3 tDefault = tAxis4.xyz();
        const Way tWay = { nFlags, tOut, tAxis4 };
        const Id tField = pProvider->tField;
        if (tField.nValue != g_0000000141C48F60 && (pStream || pPages))
        {
            const unsigned int nCount = tOut.nCount;
            const IdSpan tIds = pPages->tIds;
            void* pHeld = pPages->pContext;
            void*& pContext = pHeld;            // read through a reference, as the original's register order shows
            Id tCurrent = tIds.pData[0];
            unsigned int nStart = 0;
            Entry* pCurrent = sub_0000000140F67E30(pProvider, pContext, tCurrent.nValue, tField.nValue);
            for (int i = 1; i < nCount; ++i)
            {
                const Id tId = tIds.pData[i];
                if (tId.nValue == tCurrent.nValue)
                    continue;
                Entry* pNext = sub_0000000140F67E30(pProvider, pContext, tId.nValue, tField.nValue);
                if (pNext == pCurrent)
                    continue;
                if (!pCurrent || !tWay.Run(tPositions, tNormals, nStart, i, pCurrent))
                    Fill(View(tOut, nStart, i), tDefault);
                pCurrent = pNext;
                nStart = i;
                tCurrent = tId;
            }
            if (nStart != nCount)
            {
                if (!pCurrent || !tWay.Run(tPositions, tNormals, nStart, nCount, pCurrent))
                    Fill(View(tOut, nStart, nCount), tDefault);
            }
        }
        else
        {
            Entry* pSampler = pProvider->Fallback();
            const unsigned int nCount = tOut.nCount;
            if (!pSampler || !tWay.Run(tPositions, tNormals, 0, nCount, pSampler))
                Fill(View(tOut, 0, nCount), tDefault);
        }
    }
}

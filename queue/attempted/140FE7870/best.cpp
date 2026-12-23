struct Vec3
{
    float a[3];

    Vec3() {}
    Vec3(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vec3(const Vec3& t) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; }
    Vec3& operator=(const Vec3& t) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; return *this; }
};
struct __declspec(align(16)) Vec4
{
    float a[4];

    Vec4() {}
    Vec4(const Vec3& t, float fW) { a[0] = t.a[0]; a[1] = t.a[1]; a[2] = t.a[2]; a[3] = fW; }
    Vec3 xyz() const { return Vec3(a[0], a[1], a[2]); }
};

// A run of values with the distance between them in bytes; a distance of 0 repeats one value.
template <typename T>
struct StridedView
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    StridedView(T* pValues, unsigned int nValues, unsigned int nDistance) : pData(pValues), nCount(nValues), nStride(nDistance) {}
    template <typename U>
    StridedView(const StridedView<U>& t) : pData((T*)t.pData), nCount(t.nCount), nStride(t.nStride) {}
    StridedView Slice2(unsigned int nFirst, unsigned int nValues) const
    {
        const unsigned int nOffset = nFirst * nStride;
        return StridedView((T*)((unsigned char*)pData + nOffset), nValues, nStride);
    }
    StridedView From(unsigned int nFirst) const
    {
        return StridedView((T*)((unsigned char*)pData + nFirst * nStride), nCount - nFirst, nStride);
    }
    StridedView FromB(unsigned int nFirst) const
    {
        return StridedView((T*)((unsigned char*)pData + nStride * nFirst), nCount - nFirst, nStride);
    }
    T& operator[](unsigned int n) const
    {
        return *(T*)((unsigned char*)pData + n * nStride);
    }
    T* At(unsigned int n) const
    {
        return (T*)((unsigned char*)pData + nStride * n);
    }
    void Skip(unsigned int n)
    {
        pData = (T*)((unsigned char*)pData + n * nStride);
        nCount -= n;
    }
    StridedView SliceB(unsigned int nFirst, unsigned int nValues) const
    {
        return StridedView((T*)((unsigned char*)pData + nStride * nFirst), nValues, nStride);
    }
    StridedView Slice(unsigned int nFirst, unsigned int nValues) const
    {
        const unsigned int n = nStride;
        return StridedView((T*)((unsigned char*)pData + nFirst * n), nValues, n);
    }
};

struct Value
{
    float a[3];
};
struct Axis
{
    float a[4];
};

struct Sampler
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Sample(const StridedView<Value>& tOut, const StridedView<const Axis>& tAxes, const StridedView<const Vec3>& tPositions, const StridedView<const int>& tCursors, unsigned int nFlags);   // 0x20
};
struct Id
{
    unsigned int nValue;
};
struct Provider
{
    virtual void Slot0();
    virtual Sampler* Fallback();            // 0x08
    char unk0x08[0x20];
    Id tField;                              // 0x28
    char unk0x2C[0xC];
    bool bFlag;                             // 0x38
};
struct Pages
{
    char unk0x00[8];
    void* pContext;                         // 0x08
    char unk0x10[8];
    const Id* pIds;                         // 0x18
};
struct Stream
{
    char unk0x00[8];
    Pages* pPages;                          // 0x08
};
extern Id g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
struct Row
{
    int nX;
    int nY;
    int nZ;
};
extern Row g_0000000141D26A50[];   // 0x0000000141D26A50
extern "C" int abs(int n);
#pragma intrinsic(abs)

// The two solved bodies stand here so that the compiler knows which registers they leave alone, as the link did.
// 0x0000000140F088A0
static __declspec(noinline) int sub_0000000140F088A0(int nAxis, int nIndex)
{
    Row v = g_0000000141D26A50[nIndex];
    int nResult = 1;
    switch (nAxis)
    {
    case 0: return -v.nX;
    case 1: return v.nX;
    case 2: return -v.nY;
    case 3: return v.nY;
    case 4: return v.nZ;
    case 5: nResult = -v.nZ; break;
    default: break;
    }
    return nResult;
}
// 0x0000000140F08780
static __declspec(noinline) Vec3 sub_0000000140F08780(int nFirst, int nSecond)
{
    int nAxis = sub_0000000140F088A0(nFirst, nSecond);
    Vec3 t = Vec3(0.0f, 0.0f, 0.0f);
    t.a[static_cast<unsigned int>(abs(nAxis) - 1)] = static_cast<float>(nAxis < 0 ? -1 : 1);
    return t;
}
Sampler* sub_0000000140FEC100(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140FEC100
void sub_0000000140805AE0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x0000000140805AE0

inline Vec4 MakeAxis(int nFirst, int nSecond)
{
    const Vec3 t = sub_0000000140F08780(nFirst, nSecond);
    return Vec4(t, 0.0f);
}

// Fills the output along one fixed axis. Each point names a sampler by its id; neighbours with the same sampler go to it in one call.
// 0x0000000140FE7870
void sub_0000000140FE7870(const StridedView<Vec3>& tOut, Provider* pProvider, const StridedView<const Vec3>& tPositions, const Stream* pStream)
{
    if (tOut.nStride != sizeof(Vec3) && tOut.nCount != 1)
        return;
    const Pages* pPages = pStream ? pStream->pPages : nullptr;
    const Vec4 tAxis4 = MakeAxis(0, g_0000000141F64F2C);
    {
        const Vec3 tAxis = tAxis4.xyz();
        const unsigned int nFlags = pProvider->bFlag ? 2 : 0;
        const Id tField = pProvider->tField;
        if (tField.nValue != g_0000000141D38140.nValue && (pStream || pPages))
        {
            void* pContext = pPages->pContext;
            const Id* pIds = pPages->pIds;
            const unsigned int nCount = tOut.nCount;
            unsigned int nStart = 0;
            Id tCurrent = pIds[0];
            Sampler* pCurrent = sub_0000000140FEC100(pProvider, pContext, tCurrent.nValue, tField.nValue);
            for (unsigned int i = 1; i < nCount; ++i)
            {
                const Id tId = pIds[i];
                if (tId.nValue == tCurrent.nValue)
                    continue;
                Sampler* pNext = sub_0000000140FEC100(pProvider, pContext, tId.nValue, tField.nValue);
                if (pNext == pCurrent)
                    continue;
                if (pCurrent)
                {
                    const int nZero = 0;
                    const StridedView<Value> tCut = tOut.Slice(nStart, i - nStart);
                    pCurrent->Sample(tCut, StridedView<const Vec4>(&tAxis4, i - nStart, 0), tPositions.Slice(nStart, i - nStart), StridedView<const int>(&nZero, i - nStart, 0), nFlags);
                }
                else
                {
                    sub_0000000140805AE0((unsigned int*)tOut.Slice(nStart, i - nStart).pData, (const unsigned int*)&tAxis, i - nStart);
                }
                pCurrent = pNext;
                nStart = i;
                tCurrent = tId;
            }
            if (nStart != nCount)
            {
                if (pCurrent)
                {
                    const int nZero = 0;
                    pCurrent->Sample(tOut.Slice2(nStart, nCount - nStart), StridedView<const Vec4>(&tAxis4, nCount - nStart, 0), tPositions.Slice(nStart, nCount - nStart), StridedView<const int>(&nZero, nCount - nStart, 0), nFlags);
                }
                else
                {
                    sub_0000000140805AE0((unsigned int*)tOut.Slice2(nStart, nCount - nStart).pData, (const unsigned int*)&tAxis, nCount - nStart);
                }
            }
        }
        else
        {
            Sampler* pSampler = pProvider->Fallback();
            if (pSampler)
            {
                const int nZero = 0;
                const unsigned int nCount = tOut.nCount;
                const StridedView<Value> tCut((Value*)tOut.pData, nCount, tOut.nStride);
                pSampler->Sample(tCut, StridedView<const Vec4>(&tAxis4, nCount, 0), StridedView<const Vec3>(tPositions.pData, nCount, tPositions.nStride), StridedView<const int>(&nZero, nCount, 0), nFlags);
            }
            else
            {
                sub_0000000140805AE0((unsigned int*)tOut.pData, (const unsigned int*)&tAxis, tOut.nCount);
            }
        }
    }
}

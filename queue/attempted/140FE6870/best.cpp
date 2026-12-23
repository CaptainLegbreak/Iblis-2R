// Samples a normal for every particle: runs of particles that use the same sampler are sampled together, and particles
// without one get the absolute up axis.
extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Float3
{
    float x, y, z;
};
struct Float4
{
    float x, y, z, w;
};

template<typename T>
struct StridedView
{
    T* pData;                       // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C

    StridedView(T* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
    StridedView(const T& tValue, unsigned int n) : pData((T*)&tValue), nCount(n), nStride(0) {}
    StridedView Slice(unsigned int nStart, unsigned int n) const { return StridedView((T*)((char*)pData + nStart * nStride), n, nStride); }
};

struct Shape_140FE6870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Sample(const StridedView<Float3>& tOut, const StridedView<const Float4>& tScale, const StridedView<const float>& tCursors, const StridedView<const float>& tTimes, int nFlags) const;
};

struct Sampler_140FE6870
{
    virtual void Slot0();
    virtual Shape_140FE6870* GetDefault();
    char pad08[0x20];
    int nIndex;                     // 0x28
    char pad2C[0xC];
    bool bFlag;                     // 0x38
};

struct IdView
{
    const unsigned int* pIds;
    unsigned long long nIds;
};
struct Attributes_140FE6870
{
    void* p00;
    void* pContext;                 // 0x08
    void* p10;
    IdView tIds;                    // 0x18
};
struct Source_140FE6870
{
    void* p00;
    const Attributes_140FE6870* pAttributes;   // 0x08
};

Shape_140FE6870* sub_0000000140FEC100(const Sampler_140FE6870* pSampler, void* pContext, unsigned int nId, unsigned int nIndex);   // 0x0000000140FEC100
void sub_0000000140805AE0(void* pSource, void* pDest, int nCount);   // 0x0000000140805AE0

extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
extern int g_0000000141D38140;   // 0x0000000141D38140
struct Row_140F087D0
{
    float x;
    float y;
    float z;
    float w;
};
extern Row_140F087D0 g_0000000141D26AA0[];   // 0x0000000141D26AA0

// Defined here with its verified body: LTCG saw which registers it leaves alone.
// 0x00000001400C7050
static __declspec(noinline) float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}

static float s_fZero = 0.0f; static float s_aZero[4]; static __declspec(noinline) float NoZero() { return 0.0f; }
__forceinline Float4 Make4(float x, float y, float z, float w) { Float4 r; r.x = x; r.y = y; r.z = z; r.w = w; return r; }
__forceinline Float4 Make4b(const Float3& v, const float& w) { Float4 r; r.x = v.x; r.y = v.y; r.z = v.z; r.w = w; return r; }
__forceinline Float4 Make4c(Float3 v, float w) { Float4 r = { v.x, v.y, v.z, w }; return r; }
__forceinline void Set4(Float4* p, const Float3* v, const float& w) { p->x = v->x; p->y = v->y; p->z = v->z; p->w = w; }
__forceinline void GetAxis(Float3* p, const float* pTable, long long nRow) { p->x = sub_00000001400C7050(pTable[nRow]); p->y = sub_00000001400C7050(pTable[nRow + 1]); p->z = sub_00000001400C7050(pTable[nRow + 2]); }
__forceinline Float3 GetAxisV(const float* pTable, long long nRow) { Float3 r = { sub_00000001400C7050(pTable[nRow]), sub_00000001400C7050(pTable[nRow + 1]), sub_00000001400C7050(pTable[nRow + 2]) }; return r; }
__forceinline void SampleRun(const Shape_140FE6870* pShape, const StridedView<Float3>& tOut, const StridedView<const float>& tCursors, const Float4& tScale, const Float3& tDefault, unsigned int nStart, unsigned int nCount, int nFlags)
{
    const StridedView<Float3> tRun = tOut.Slice(nStart, nCount);
    if (pShape)
        pShape->Sample(tRun, StridedView<const Float4>(tScale, nCount), tCursors.Slice(nStart, nCount), StridedView<const float>(0.0f, nCount), nFlags);
    else
        sub_0000000140805AE0(tRun.pData, (void*)&tDefault, nCount);
}
// 0x0000000140FE6870
void sub_0000000140FE6870(const StridedView<Float3>& tOut, Sampler_140FE6870* pSampler, const StridedView<const float>& tCursors, const Source_140FE6870* pSource)
{
    if (tOut.nStride != 0xC && tOut.nCount != 1)
        return;
    const Attributes_140FE6870* pAttributes = pSource ? pSource->pAttributes : nullptr;
    const long long nRow = (long long)g_0000000141F64F2C << 2;
    const float* pTable = &g_0000000141D26AA0[0].x;
    const float fX = sub_00000001400C7050(pTable[nRow]);
    const float fY = sub_00000001400C7050(pTable[nRow + 1]);
    const float fZ = sub_00000001400C7050(pTable[nRow + 2]);
    const Float4 tScale = Make4(fX, fY, fZ, (float)(fZ < -1.0f));
    const Float3 tDefault = { fX, fY, fZ };
    const int nFlags = pSampler->bFlag ? 2 : 0;
    const int nIndex = pSampler->nIndex;
    if (nIndex != g_0000000141D38140 && (pSource || pAttributes))
    {
        const IdView tIds = pAttributes->tIds;
        void* pContext = pAttributes->pContext;
        const unsigned int nCount = tOut.nCount;
        unsigned int nStart = 0;
        unsigned int nLast = tIds.pIds[0];
        Shape_140FE6870* pShape = sub_0000000140FEC100(pSampler, pContext, nLast, nIndex);
        for (unsigned int i = 1; i < nCount; i++)
        {
            const unsigned int nId = tIds.pIds[i];
            if (nId != nLast)
            {
                Shape_140FE6870* pNext = sub_0000000140FEC100(pSampler, pContext, nId, nIndex);
                if (pNext != pShape)
                {
                    SampleRun(pShape, tOut, tCursors, tScale, tDefault, nStart, i - nStart, nFlags);
                    pShape = pNext;
                    nStart = i;
                    nLast = nId;
                }
            }
        }
        if (nStart != nCount)
            SampleRun(pShape, tOut, tCursors, tScale, tDefault, nStart, nCount - nStart, nFlags);
    }
    else
    {
        Shape_140FE6870* pShape = pSampler->GetDefault();
        SampleRun(pShape, tOut, tCursors, tScale, tDefault, 0, tOut.nCount, nFlags);
    }
}

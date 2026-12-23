// Works out the weights of the points collected so far from their distances (the shape's cached evaluator when it is of
// the right type, else its default one; zero when there is none or it fails) and adds the weighted values and the
// weights to the running sums.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_141033100
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_141033100(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p) { nFlags = nF; nCount = n; nStride = nS; }
};
struct Input_141033100
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_141033100(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Entry
{
    virtual void Slot0();
    virtual bool Evaluate(const Span_141033100& tOut, const Input_141033100& tIn);
    char unk0x08[0x8];
    int nType;                        // 0x10
};
struct Shape_141033100
{
    virtual void Slot0();
    virtual Entry* Create();
    char unk0x08[0x20];
    unsigned int nId;                       // 0x28
};
Entry* sub_000000014107B220(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x000000014107B220
int sub_0000000140F3DFC0();   // 0x0000000140F3DFC0

struct Medium_141033100
{
    char unk0x00[0x8];
    void* pContext;                         // 0x08
};
struct Owner_141033100
{
    char unk0x00[0x8];
    Medium_141033100* pMedium;                    // 0x08
};

// A value of one int, written as an array like its wider siblings.
struct Vec_141033100
{
    int aValues[1];

    Vec_141033100 operator*(float f) const
    {
        float aScaled[1];
        for (unsigned int j = 0; j < 1; ++j)
            aScaled[j] = (float)aValues[j] * f;
        Vec_141033100 t;
        for (unsigned int j = 0; j < 1; ++j)
            t.aValues[j] = (int)aScaled[j];
        return t;
    }
    Vec_141033100& operator+=(const Vec_141033100& t)
    {
        for (unsigned int j = 0; j < 1; ++j)
            aValues[j] += t.aValues[j];
        return *this;
    }
};

struct Walk_141033100
{
    const char* p;
    unsigned int nStride;

    Walk_141033100(const void* pStart, unsigned int n) : p((const char*)pStart), nStride(n) {}
    const float& operator*() const { return *(const float*)p; }
    Walk_141033100& operator++() { p += nStride; return *this; }
};

struct Sink_141033100
{
    char unk0x00[0x8];
    Vec_141033100 tSum;                     // 0x08
    Vec_141033100 tAverage;                 // 0x0C
    float fWeight;                          // 0x10
    unsigned int nCount;                    // 0x14
    char unk0x18[0x8];
    Shape_141033100* pShape;                // 0x20
    Owner_141033100* pOwner;                // 0x28
    char unk0x30[0x10];
    Vec_141033100* pValues;                 // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50
    unsigned int nKey;                      // 0x54

    void Flush(unsigned int nNew);
};

static __forceinline Entry* Find(Shape_141033100* pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)
{
    Entry* pEvaluator = sub_000000014107B220(pContext, nFirst, nSecond);
    if (pEvaluator && pEvaluator->nType == sub_0000000140F3DFC0())
        return pEvaluator;
    return pSelf->Create();
}

static __forceinline bool Sample(Entry* pEvaluator, const Span_141033100& tOut, float* pIn, unsigned int nNew)
{
    if (!pEvaluator)
        return false;
    Span_141033100 tPart = tOut;
    tPart.nCount = tOut.nCount;
    return pEvaluator->Evaluate(tPart, Input_141033100(pIn, nNew, tOut.nStride));
}

static __forceinline void Clear(const Span_141033100& t)
{
    const unsigned int nBytes = t.nCount * 4;
    memset(t.pData, 0, nBytes > t.nStride ? nBytes : t.nStride);
}

// 0x0000000141033100
void Sink_141033100::Flush(unsigned int nNew)
{
    float aWeights[64];
    Shape_141033100* pTheShape = pShape;
    float* pIn = pDistances;
    Span_141033100 tOut(aWeights, nNew, 4, 0x1F);
    Entry* pEvaluator = Find(pTheShape, pOwner->pMedium->pContext, nKey, pTheShape->nId);
    if (!Sample(pEvaluator, tOut, pIn, nNew))
    {
        Clear(tOut);
    }
    Vec_141033100 tTheSum = tSum;
    float fTheWeight = fWeight;
    if (nNew > 0)
    {
        const float* pWeight = (const float*)tOut.pData;
        const Vec_141033100* pValue = pValues;
        for (unsigned int i = 0; i < nNew; ++i)
        {
            const float f = *pWeight;
            tTheSum += *pValue * f;
            fTheWeight += f;
            ++pValue;
            pWeight = (const float*)((const char*)pWeight + tOut.nStride);
        }
    }
    tSum = tTheSum;
    fWeight = fTheWeight;
    nCount += nNew;
}

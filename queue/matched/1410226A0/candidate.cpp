// Works out the weights of the points collected so far from their distances (the shape's cached evaluator when it is of
// the right type, else its default one; zero when there is none or it fails) and adds the weighted values to the
// running sum.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_1410226A0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_1410226A0(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p) { nFlags = nF; nCount = n; nStride = nS; }
};
struct Input_1410226A0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_1410226A0(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Entry
{
    virtual void Slot0();
    virtual bool Evaluate(const Span_1410226A0& tOut, const Input_1410226A0& tIn);
    char unk0x08[0x8];
    int nType;                        // 0x10
};
struct Shape_1410226A0
{
    virtual void Slot0();
    virtual Entry* Create();
    char unk0x08[0x20];
    unsigned int nId;                       // 0x28
};
Entry* sub_000000014107B220(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x000000014107B220
int sub_0000000140F3DFC0();   // 0x0000000140F3DFC0

struct Medium_1410226A0
{
    char unk0x00[0x8];
    void* pContext;                         // 0x08
};
struct Owner_1410226A0
{
    char unk0x00[0x8];
    Medium_1410226A0* pMedium;                    // 0x08
};

// A value of 3 floats; its arithmetic runs over the components.
struct Vec_1410226A0
{
    float aValues[3];

    Vec_1410226A0 operator*(float f) const
    {
        Vec_1410226A0 t;
        for (unsigned int j = 0; j < 3; ++j)
            t.aValues[j] = aValues[j] * f;
        return t;
    }
    Vec_1410226A0& operator+=(const Vec_1410226A0& t)
    {
        for (unsigned int j = 0; j < 3; ++j)
            aValues[j] += t.aValues[j];
        return *this;
    }
};

struct Walk_1410226A0
{
    const char* p;
    unsigned int nStride;

    Walk_1410226A0(const void* pStart, unsigned int n) : p((const char*)pStart), nStride(n) {}
    const float& operator*() const { return *(const float*)p; }
    Walk_1410226A0& operator++() { p += nStride; return *this; }
};

struct Sink_1410226A0
{
    char unk0x00[0x8];
    Vec_1410226A0 tSum;                     // 0x08
    unsigned int nCount;                    // 0x14
    char unk0x18[0x8];
    Shape_1410226A0* pShape;                // 0x20
    Owner_1410226A0* pOwner;                // 0x28
    char unk0x30[0x10];
    Vec_1410226A0* pValues;                 // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50
    unsigned int nKey;                      // 0x54

    void Flush(unsigned int nNew);
};

static __forceinline Entry* Find(Shape_1410226A0* pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)
{
    Entry* pEvaluator = sub_000000014107B220(pContext, nFirst, nSecond);
    if (pEvaluator && pEvaluator->nType == sub_0000000140F3DFC0())
        return pEvaluator;
    return pSelf->Create();
}

static __forceinline bool Sample(Entry* pEvaluator, const Span_1410226A0& tOut, float* pIn, unsigned int nNew)
{
    if (!pEvaluator)
        return false;
    Span_1410226A0 tPart = tOut;
    tPart.nCount = tOut.nCount;
    return pEvaluator->Evaluate(tPart, Input_1410226A0(pIn, nNew, tOut.nStride));
}

static __forceinline void Clear(const Span_1410226A0& t)
{
    const unsigned int nBytes = t.nCount * 4;
    memset(t.pData, 0, nBytes > t.nStride ? nBytes : t.nStride);
}

// 0x00000001410226A0
void Sink_1410226A0::Flush(unsigned int nNew)
{
    float aWeights[64];
    Shape_1410226A0* pTheShape = pShape;
    float* pIn = pDistances;
    Span_1410226A0 tOut(aWeights, nNew, 4, 0x1F);
    Entry* pEvaluator = Find(pTheShape, pOwner->pMedium->pContext, nKey, pTheShape->nId);
    if (!Sample(pEvaluator, tOut, pIn, nNew))
    {
        Clear(tOut);
    }
    Vec_1410226A0 tTheSum = tSum;
    if (nNew > 0)
    {
        const float* pWeight = (const float*)tOut.pData;
        const Vec_1410226A0* pValue = pValues;
        for (unsigned int i = 0; i < nNew; ++i)
        {
            const float f = *pWeight;
            tTheSum += *pValue * f;
            ++pValue;
            pWeight = (const float*)((const char*)pWeight + tOut.nStride);
        }
    }
    tSum = tTheSum;
    nCount += nNew;
}

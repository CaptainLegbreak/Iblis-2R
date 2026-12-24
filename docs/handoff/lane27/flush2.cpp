// Works out the weights of the points collected so far from their distances (the curve's cached evaluator when it is of
// the current generation, else a new one; zero when there is none or it fails) and adds the weighted values and the
// weights to the running sums.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_140FAF320
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_140FAF320(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p) { nFlags = nF; nCount = n; nStride = nS; }
};
struct Input_140FAF320
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_140FAF320(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Evaluator_140FAF320
{
    virtual void Slot0();
    virtual bool Evaluate(const Span_140FAF320& tOut, const Input_140FAF320& tIn);
    char unk0x08[0x8];
    int nType;                        // 0x10
};
struct Curve_140FAF320
{
    virtual void Slot0();
    virtual Evaluator_140FAF320* Create();
    char unk0x08[0x20];
    unsigned int nId;                       // 0x28
};
Evaluator_140FAF320* sub_0000000140FF6F50(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140FF6F50
int sub_0000000140EB9C90();   // 0x0000000140EB9C90

struct Medium_140FAF320
{
    char unk0x00[0x8];
    void* pContext;                         // 0x08
};
struct Owner_140FAF320
{
    char unk0x00[0x8];
    Medium_140FAF320* pMedium;                    // 0x08
};

// A value of 2 floats; its arithmetic runs over the components.
struct Vec_140FAF320
{
    float aValues[2];
};

struct Walk_140FAF320
{
    const char* p;
    unsigned int nStride;

    Walk_140FAF320(const void* pStart, unsigned int n) : p((const char*)pStart), nStride(n) {}
    const float& operator*() const { return *(const float*)p; }
    Walk_140FAF320& operator++() { p += nStride; return *this; }
};

struct Sink_140FAF320
{
    char unk0x00[0x8];
    Vec_140FAF320 tSum;                           // 0x08
    Vec_140FAF320 tAverage;                       // 0x10
    float fWeight;                          // 0x18
    unsigned int nCount;                    // 0x1C
    char unk0x20[0x8];
    Curve_140FAF320* pCurve;                      // 0x28
    Owner_140FAF320* pOwner;                      // 0x30
    char unk0x38[0x10];
    Vec_140FAF320* pValues;                       // 0x48
    float* pDistances;                      // 0x50
    unsigned int nPending;                  // 0x58
    unsigned int nKey;                      // 0x5C

    void Flush(unsigned int nNew);
};

static __forceinline Evaluator_140FAF320* Find(Curve_140FAF320* pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)
{
    Evaluator_140FAF320* pEvaluator = sub_0000000140FF6F50(pContext, nFirst, nSecond);
    if (pEvaluator && pEvaluator->nType == sub_0000000140EB9C90())
        return pEvaluator;
    return pSelf->Create();
}

static __forceinline bool Sample(Evaluator_140FAF320* pEvaluator, const Span_140FAF320& tOut, float* pIn, unsigned int nNew)
{
    if (!pEvaluator)
        return false;
    Span_140FAF320 tPart = tOut;
    tPart.nCount = tOut.nCount;
    return pEvaluator->Evaluate(tPart, Input_140FAF320(pIn, nNew, tOut.nStride));
}

static __forceinline void Clear(const Span_140FAF320& t)
{
    const unsigned int nBytes = t.nCount * 4;
    memset(t.pData, 0, nBytes > t.nStride ? nBytes : t.nStride);
}

// 0x0000000140FAF320
void Sink_140FAF320::Flush(unsigned int nNew)
{
    float aWeights[64];
    Curve_140FAF320* pTheCurve = pCurve;
    float* pIn = pDistances;
    Span_140FAF320 tOut(aWeights, nNew, 4, 0x1F);
    Evaluator_140FAF320* pEvaluator = Find(pTheCurve, pOwner->pMedium->pContext, nKey, pTheCurve->nId);
    if (!Sample(pEvaluator, tOut, pIn, nNew))
    {
        Clear(tOut);
    }
    Vec_140FAF320 tTheSum = tSum;
    float fTheWeight = fWeight;
    if (nNew > 0)
    {
        const float* pWeight = (const float*)tOut.pData;
        const Vec_140FAF320* pValue = pValues;
        for (unsigned int i = 0; i < nNew; ++i)
        {
            const float f = *pWeight;
            for (unsigned int j = 0; j < 2; ++j)
                tTheSum.aValues[j] += pValue->aValues[j] * f;
            fTheWeight += f;
            ++pValue;
            pWeight = (const float*)((const char*)pWeight + tOut.nStride);
        }
    }
    tSum = tTheSum;
    fWeight = fTheWeight;
    nCount += nNew;
}

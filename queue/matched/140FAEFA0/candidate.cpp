// Works out the weights of the points collected so far from their distances (the shape's cached evaluator when it is of
// the right type, else its default one; zero when there is none or it fails) and adds the weighted values and the
// weights to the running sums.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_140FAEFA0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_140FAEFA0(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p) { nFlags = nF; nCount = n; nStride = nS; }
};
struct Input_140FAEFA0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_140FAEFA0(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Entry
{
    virtual void Slot0();
    virtual bool Evaluate(const Span_140FAEFA0& tOut, const Input_140FAEFA0& tIn);
    char unk0x08[0x8];
    int nType;                        // 0x10
};
struct Shape_140FAEFA0
{
    virtual void Slot0();
    virtual Entry* Create();
    char unk0x08[0x20];
    unsigned int nId;                       // 0x28
};
Entry* sub_0000000140FF6F50(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140FF6F50
int sub_0000000140EB9C90();   // 0x0000000140EB9C90

struct Medium_140FAEFA0
{
    char unk0x00[0x8];
    void* pContext;                         // 0x08
};
struct Owner_140FAEFA0
{
    char unk0x00[0x8];
    Medium_140FAEFA0* pMedium;                    // 0x08
};

// A value of 4 floats; its arithmetic runs over the components.
struct Vec_140FAEFA0
{
    float aValues[4];

    Vec_140FAEFA0 operator*(float f) const
    {
        Vec_140FAEFA0 t;
        for (unsigned int j = 0; j < 4; ++j)
            t.aValues[j] = aValues[j] * f;
        return t;
    }
    Vec_140FAEFA0& operator+=(const Vec_140FAEFA0& t)
    {
        for (unsigned int j = 0; j < 4; ++j)
            aValues[j] += t.aValues[j];
        return *this;
    }
};

struct Walk_140FAEFA0
{
    const char* p;
    unsigned int nStride;

    Walk_140FAEFA0(const void* pStart, unsigned int n) : p((const char*)pStart), nStride(n) {}
    const float& operator*() const { return *(const float*)p; }
    Walk_140FAEFA0& operator++() { p += nStride; return *this; }
};

struct Sink_140FAEFA0
{
    char unk0x00[0x8];
    Vec_140FAEFA0 tSum;                     // 0x08
    Vec_140FAEFA0 tAverage;                 // 0x18
    float fWeight;                          // 0x28
    unsigned int nCount;                    // 0x2C
    char unk0x30[0x8];
    Shape_140FAEFA0* pShape;                // 0x38
    Owner_140FAEFA0* pOwner;                // 0x40
    char unk0x48[0x10];
    Vec_140FAEFA0* pValues;                 // 0x58
    float* pDistances;                      // 0x60
    unsigned int nPending;                  // 0x68
    unsigned int nKey;                      // 0x6C

    void Flush(unsigned int nNew);
};

static __forceinline Entry* Find(Shape_140FAEFA0* pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)
{
    Entry* pEvaluator = sub_0000000140FF6F50(pContext, nFirst, nSecond);
    if (pEvaluator && pEvaluator->nType == sub_0000000140EB9C90())
        return pEvaluator;
    return pSelf->Create();
}

static __forceinline bool Sample(Entry* pEvaluator, const Span_140FAEFA0& tOut, float* pIn, unsigned int nNew)
{
    if (!pEvaluator)
        return false;
    Span_140FAEFA0 tPart = tOut;
    tPart.nCount = tOut.nCount;
    return pEvaluator->Evaluate(tPart, Input_140FAEFA0(pIn, nNew, tOut.nStride));
}

static __forceinline void Clear(const Span_140FAEFA0& t)
{
    const unsigned int nBytes = t.nCount * 4;
    memset(t.pData, 0, nBytes > t.nStride ? nBytes : t.nStride);
}

// 0x0000000140FAEFA0
void Sink_140FAEFA0::Flush(unsigned int nNew)
{
    float aWeights[64];
    Shape_140FAEFA0* pTheShape = pShape;
    float* pIn = pDistances;
    Span_140FAEFA0 tOut(aWeights, nNew, 4, 0x1F);
    Entry* pEvaluator = Find(pTheShape, pOwner->pMedium->pContext, nKey, pTheShape->nId);
    if (!Sample(pEvaluator, tOut, pIn, nNew))
    {
        Clear(tOut);
    }
    Vec_140FAEFA0 tTheSum = tSum;
    float fTheWeight = fWeight;
    if (nNew > 0)
    {
        const float* pWeight = (const float*)tOut.pData;
        const Vec_140FAEFA0* pValue = pValues;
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

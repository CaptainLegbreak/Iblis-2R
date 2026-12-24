// Works out the weights of the points collected so far from their distances (the shape's cached evaluator when it is of
// the right type, else its default one; zero when there is none or it fails) and adds the weighted values and the
// weights to the running sums.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_140FAEE30
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_140FAEE30(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p) { nFlags = nF; nCount = n; nStride = nS; }
};
struct Input_140FAEE30
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_140FAEE30(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Entry
{
    virtual void Slot0();
    virtual bool Evaluate(const Span_140FAEE30& tOut, const Input_140FAEE30& tIn);
    char unk0x08[0x8];
    int nType;                        // 0x10
};
struct Shape_140FAEE30
{
    virtual void Slot0();
    virtual Entry* Create();
    char unk0x08[0x20];
    unsigned int nId;                       // 0x28
};
Entry* sub_0000000140FF6F50(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140FF6F50
int sub_0000000140EB9C90();   // 0x0000000140EB9C90

struct Medium_140FAEE30
{
    char unk0x00[0x8];
    void* pContext;                         // 0x08
};
struct Owner_140FAEE30
{
    char unk0x00[0x8];
    Medium_140FAEE30* pMedium;                    // 0x08
};

// A value of one int, written as an array like its wider siblings.
struct Vec_140FAEE30
{
    int aValues[1];

    Vec_140FAEE30 operator*(float f) const
    {
        float aScaled[1];
        for (unsigned int j = 0; j < 1; ++j)
            aScaled[j] = (float)aValues[j] * f;
        Vec_140FAEE30 t;
        for (unsigned int j = 0; j < 1; ++j)
            t.aValues[j] = (int)aScaled[j];
        return t;
    }
    Vec_140FAEE30& operator+=(const Vec_140FAEE30& t)
    {
        for (unsigned int j = 0; j < 1; ++j)
            aValues[j] += t.aValues[j];
        return *this;
    }
};

struct Walk_140FAEE30
{
    const char* p;
    unsigned int nStride;

    Walk_140FAEE30(const void* pStart, unsigned int n) : p((const char*)pStart), nStride(n) {}
    const float& operator*() const { return *(const float*)p; }
    Walk_140FAEE30& operator++() { p += nStride; return *this; }
};

struct Sink_140FAEE30
{
    char unk0x00[0x8];
    Vec_140FAEE30 tSum;                     // 0x08
    Vec_140FAEE30 tAverage;                 // 0x0C
    float fWeight;                          // 0x10
    unsigned int nCount;                    // 0x14
    char unk0x18[0x8];
    Shape_140FAEE30* pShape;                // 0x20
    Owner_140FAEE30* pOwner;                // 0x28
    char unk0x30[0x10];
    Vec_140FAEE30* pValues;                 // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50
    unsigned int nKey;                      // 0x54

    void Flush(unsigned int nNew);
};

static __forceinline Entry* Find(Shape_140FAEE30* pSelf, void* pContext, const unsigned int& nFirst, unsigned int nSecond)
{
    Entry* pEvaluator = sub_0000000140FF6F50(pContext, nFirst, nSecond);
    if (pEvaluator && pEvaluator->nType == sub_0000000140EB9C90())
        return pEvaluator;
    return pSelf->Create();
}

static __forceinline bool Sample(Entry* pEvaluator, const Span_140FAEE30& tOut, float* pIn, unsigned int nNew)
{
    if (!pEvaluator)
        return false;
    Span_140FAEE30 tPart = tOut;
    tPart.nCount = tOut.nCount;
    return pEvaluator->Evaluate(tPart, Input_140FAEE30(pIn, nNew, tOut.nStride));
}

static __forceinline void Clear(const Span_140FAEE30& t)
{
    const unsigned int nBytes = t.nCount * 4;
    memset(t.pData, 0, nBytes > t.nStride ? nBytes : t.nStride);
}

// 0x0000000140FAEE30
void Sink_140FAEE30::Flush(unsigned int nNew)
{
    float aWeights[64];
    Shape_140FAEE30* pTheShape = pShape;
    float* pIn = pDistances;
    Span_140FAEE30 tOut(aWeights, nNew, 4, 0x1F);
    Entry* pEvaluator = Find(pTheShape, pOwner->pMedium->pContext, nKey, pTheShape->nId);
    if (!Sample(pEvaluator, tOut, pIn, nNew))
    {
        Clear(tOut);
    }
    Vec_140FAEE30 tTheSum = tSum;
    float fTheWeight = fWeight;
    if (nNew > 0)
    {
        const float* pWeight = (const float*)tOut.pData;
        const Vec_140FAEE30* pValue = pValues;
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

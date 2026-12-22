// Pulls nFrames gain samples for a voice from its current curve (the cached one when its generation is current,
// else a fresh one from the source; silence when there is none or it fails), then adds the gain-weighted pan
// vectors and the gains to the voice's running sums.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Span_1410335F0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int nFlags;                    // 0x10

    Span_1410335F0(void* p, unsigned int n, unsigned int nS, unsigned int nF) : pData(p), nCount(n), nStride(nS), nFlags(nF) {}
};
struct Input_1410335F0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Input_1410335F0(void* p, unsigned int n, unsigned int nS) : pData(p), nCount(n), nStride(nS) {}
};
struct Entry
{
    virtual void Slot0();
    virtual bool Fill(Span_1410335F0 tOut, Input_1410335F0 tIn);
    char pad08[8];
    int nGeneration;                        // 0x10
};
struct Source_1410335F0
{
    virtual void Slot0();
    virtual Entry* Create();
    char pad08[0x20];
    unsigned int nId;                       // 0x28
};
Entry* sub_000000014107B220(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x000000014107B220
int sub_0000000140F3DFC0();   // 0x0000000140F3DFC0

struct Inner_1410335F0
{
    char pad00[8];
    void* pContext;                         // 0x08
};
struct Outer_1410335F0
{
    char pad00[8];
    Inner_1410335F0* pInner;                // 0x08
};
struct Pan_1410335F0
{
    float fX;
    float fY;
};

struct Voice_1410335F0
{
    char pad00[8];
    float fSumX;                            // 0x08
    float fSumY;                            // 0x0C
    char pad10[8];
    float fSumGain;                         // 0x18
    unsigned int nFrames;                   // 0x1C
    char pad20[8];
    Source_1410335F0* pSource;              // 0x28
    Outer_1410335F0* pOuter;                // 0x30
    char pad38[0x10];
    Pan_1410335F0* pPan;                    // 0x48
    void* pInput;                           // 0x50
    char pad58[4];
    unsigned int nKey;                      // 0x5C

    void Mix(unsigned int nCount);
};

// 0x00000001410335F0
void Voice_1410335F0::Mix(unsigned int nCount)
{
    float aGains[64];
    Source_1410335F0* pSrc = pSource;
    void* pIn = pInput;
    Span_1410335F0 tOut(aGains, nCount, 4, 0x1F);
    Entry* pEntry = sub_000000014107B220(pOuter->pInner->pContext, nKey, pSrc->nId);
    if (!pEntry || pEntry->nGeneration != sub_0000000140F3DFC0())
        pEntry = pSrc->Create();
    if (!pEntry || !pEntry->Fill(tOut, Input_1410335F0(pIn, nCount, 4)))
    {
        unsigned int nBytes = nCount * 4;
        memset(aGains, 0, nBytes > 4 ? nBytes : 4);
    }
    float fX = fSumX;
    float fY = fSumY;
    float fG = fSumGain;
    const Pan_1410335F0* pPanEntry = pPan;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        float fGain = aGains[i];
        fG += fGain;
        fX += fGain * pPanEntry[i].fX;
        fY += fGain * pPanEntry[i].fY;
    }
    nFrames += nCount;
    fSumX = fX;
    fSumY = fY;
    fSumGain = fG;
}

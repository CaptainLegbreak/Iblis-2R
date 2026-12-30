struct Floats_140FF6480
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08

    Floats_140FF6480(float* p, unsigned int n) : pData(p), nCount(n) {}
};
struct Random_140FF6480
{
    void* pGenerator;                       // 0x00
    const unsigned int* pTable;             // 0x08
    unsigned int nTable;                    // 0x10

    void Fill(unsigned int nMethod, const Floats_140FF6480& tOut, unsigned int nOffset, unsigned int nCount);   // 0x0000000140FF6480
};
struct Settings_14100F8F0
{
    char a00[0x78];
    float* pPoints;              // 0x78
    unsigned int nPoints;                   // 0x80
    char a84[0x4];
    Random_140FF6480* pRandom;              // 0x88
    int nWeighted;                          // 0x90
};
struct Context_14100F8F0
{
    Settings_14100F8F0* pSettings;          // 0x00
};
typedef void Sample_14100F8F0(Context_14100F8F0& tContext, const float* pRandom, float* pFirst, float* pLast);
extern Sample_14100F8F0* g_0000000141E76B98;   // 0x0000000141E76B98
extern Sample_14100F8F0* g_0000000141E76B90;   // 0x0000000141E76B90
typedef void Transform_14100F8F0(Context_14100F8F0& tContext, float* pFirst, float* pLast);

// Makes nCount random points in blocks of at most 256: each block draws its random numbers, turns them into points
// and hands them to the optional second step. Without a buffer in the settings each block goes to a local one.
// 0x000000014100F8F0
void sub_000000014100F8F0(Transform_14100F8F0* pfnTransform, Context_14100F8F0& tContext, unsigned int nCount)
{
    Settings_14100F8F0* const pSettings = tContext.pSettings;
    const unsigned int nMethod = 3 + (pSettings->nWeighted != 0);
    alignas(32) float aRandom[256 * 4];
    float* pPoints = pSettings->pPoints;
    const bool bKeep = pPoints && pSettings->nPoints;
    if (!bKeep)
        pPoints = (float*)&aRandom;
    const unsigned int nStride = bKeep ? 12 : 0;
    for (unsigned int nLeft = nCount; nLeft != 0;)
    {
        Settings_14100F8F0* const pNow = tContext.pSettings;
        const unsigned int nBlock = nLeft > 256 ? 256 : nLeft;
        float* const pLast = pPoints + nBlock * 3;
        const Floats_140FF6480 tRandom(aRandom, nBlock * nMethod);
        pNow->pRandom->Fill(nMethod, tRandom, nCount - nLeft, nBlock);
        if (!pSettings->nWeighted)
            g_0000000141E76B98(tContext, aRandom, pPoints, pLast);
        else
            g_0000000141E76B90(tContext, aRandom, pPoints, pLast);
        if (pfnTransform)
            pfnTransform(tContext, pPoints, pLast);
        pPoints = (float*)((char*)pPoints + nBlock * nStride);
        nLeft -= nBlock;
    }
}

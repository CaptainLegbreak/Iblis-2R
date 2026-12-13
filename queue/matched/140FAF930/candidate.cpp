// Sets how many of the up to 24 weight pairs are used and resets each used pair to 1.0.
struct Weights_0000000140FAF930
{
    char aUnk0x00[0x38];
    unsigned int nCount;      // 0x38
    char aStorage[0x10C];     // 0x3C: the pairs start at the first 4-byte boundary after +0x3F
};

// 0x0000000140FAF930
void sub_0000000140FAF930(Weights_0000000140FAF930* pThis, unsigned int nCount)
{
    unsigned int n = nCount <= 24 ? nCount : 24;
    if (n <= 24)
        pThis->nCount = n;
    if (n)
    {
        float* pPair = (float*)(((unsigned long long)pThis + 0x3F) & ~3ull);
        for (unsigned long long i = n; i != 0; --i)
        {
            pPair[0] = 1.0f;
            pPair[1] = 1.0f;
            pPair += 2;
        }
    }
}

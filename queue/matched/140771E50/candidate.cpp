void sub_0000000140771E20(void* p1, void* p2, void* p3, int n4, int n5);   // 0x0000000140771E20

typedef void* (*SysAlloc_140775150)(unsigned long long nSize, int nFlags);
extern SysAlloc_140775150 g_00000001418A8128;   // 0x00000001418A8128

// A four-byte state the caller passes by value; its flag is the retry answer.
struct Retry_140771E50
{
    bool bRetry;
    unsigned char aPad[3];
};

// Aligned allocation: over-allocates by the alignment plus 15, aligns up, and stores the requested size and the raw
// pointer just below the result. On failure it reports through 0x140771E20, which may ask for one retry
// (the retried block is not used), and returns null.
// 0x0000000140771E50
void* sub_0000000140771E50(unsigned long long nSize, unsigned int nAlignment, int nFlags, Retry_140771E50 tRetry)
{
    unsigned int nPadding = nAlignment + 15;
    unsigned long long nTotal = nSize + nPadding;
    SysAlloc_140775150 pfnAlloc = g_00000001418A8128;
    void* pRaw = pfnAlloc(nTotal, nFlags);
    if (!pRaw)
    {
        tRetry.bRetry = false;
        sub_0000000140771E20(&tRetry.bRetry, pRaw, (void*)nTotal, nAlignment, nFlags);
        if (tRetry.bRetry)
        {
            SysAlloc_140775150 pfnRetry = *(SysAlloc_140775150 volatile*)&g_00000001418A8128;   // non-original: volatile keeps the pointer load apart from the call
            pfnRetry(nTotal, nFlags);
        }
        return nullptr;
    }
    unsigned long long* pResult = (unsigned long long*)(((unsigned long long)pRaw + nPadding) & (0 - (unsigned long long)nAlignment));
    pResult[-2] = nSize;
    pResult[-1] = (unsigned long long)pRaw;
    return pResult;
}

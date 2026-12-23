void sub_00000001407E2F40(void* p1, void* p2, void* p3, int n4, int n5);   // 0x00000001407E2F40

typedef void* (*SysAlloc_1407E6270)(unsigned long long nSize, int nFlags);
extern SysAlloc_1407E6270 g_0000000141997268;   // 0x0000000141997268

// A four-byte state the caller passes by value; its flag is the retry answer.
struct Retry_1407E2F70
{
    bool bRetry;
    unsigned char aPad[3];
};

// Aligned allocation: over-allocates by the alignment plus 15, aligns up, and stores the requested size and the raw
// pointer just below the result. On failure it reports through 0x1407E2F40, which may ask for one retry
// (the retried block is not used), and returns null.
// 0x00000001407E2F70
void* sub_00000001407E2F70(unsigned long long nSize, unsigned int nAlignment, int nFlags, Retry_1407E2F70 tRetry)
{
    unsigned int nPadding = nAlignment + 15;
    unsigned long long nTotal = nSize + nPadding;
    SysAlloc_1407E6270 pfnAlloc = g_0000000141997268;
    void* pRaw = pfnAlloc(nTotal, nFlags);
    if (!pRaw)
    {
        tRetry.bRetry = false;
        sub_00000001407E2F40(&tRetry.bRetry, pRaw, (void*)nTotal, nAlignment, nFlags);
        if (tRetry.bRetry)
        {
            SysAlloc_1407E6270 pfnRetry = *(SysAlloc_1407E6270 volatile*)&g_0000000141997268;   // non-original: volatile keeps the pointer load apart from the call
            pfnRetry(nTotal, nFlags);
        }
        return nullptr;
    }
    unsigned long long* pResult = (unsigned long long*)(((unsigned long long)pRaw + nPadding) & (0 - (unsigned long long)nAlignment));
    pResult[-2] = nSize;
    pResult[-1] = (unsigned long long)pRaw;
    return pResult;
}

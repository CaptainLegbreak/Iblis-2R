struct Inner_0000000140710300
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

void sub_00000001406F6070(Inner_0000000140710300* pDest, const Inner_0000000140710300* pSource);   // 0x00000001406F6070

struct Entry_0000000140710300
{
    Inner_0000000140710300 tInner;      // 0x00
    int nValue;                         // 0x18
};

// Copy-constructs the entries of [pFirst, pLast) into raw storage at pDest (empty inner part, then its copy, then
// the value); returns the end of the copied range. The first argument is not used.
// 0x0000000140710300
Entry_0000000140710300* sub_0000000140710300(void* pUnused, const Entry_0000000140710300* pFirst, const Entry_0000000140710300* pLast, Entry_0000000140710300* pDest)
{
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<const char*>(pDest);
        do
        {
            const Entry_0000000140710300* pSource = reinterpret_cast<const Entry_0000000140710300*>(reinterpret_cast<const char*>(pDest) + nDelta);
            pDest->tInner.p00 = nullptr;
            pDest->tInner.p08 = nullptr;
            pDest->tInner.p10 = nullptr;
            sub_00000001406F6070(&pDest->tInner, &pSource->tInner);
            pDest->nValue = pSource->nValue;
            ++pDest;
        } while (reinterpret_cast<const Entry_0000000140710300*>(reinterpret_cast<const char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}

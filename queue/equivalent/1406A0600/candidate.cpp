struct Inner_00000001406A0600
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

void sub_0000000140686440(Inner_00000001406A0600* pDest, const Inner_00000001406A0600* pSource);   // 0x0000000140686440

struct Entry_00000001406A0600
{
    Inner_00000001406A0600 tInner;      // 0x00
    int nValue;                         // 0x18
};

// Copy-constructs the entries of [pFirst, pLast) into raw storage at pDest (empty inner part, then its copy, then
// the value); returns the end of the copied range. The first argument is not used.
// 0x00000001406A0600
Entry_00000001406A0600* sub_00000001406A0600(void* pUnused, const Entry_00000001406A0600* pFirst, const Entry_00000001406A0600* pLast, Entry_00000001406A0600* pDest)
{
    if (pFirst != pLast)
    {
        const long long nDelta = reinterpret_cast<const char*>(pFirst) - reinterpret_cast<const char*>(pDest);
        do
        {
            const Entry_00000001406A0600* pSource = reinterpret_cast<const Entry_00000001406A0600*>(reinterpret_cast<const char*>(pDest) + nDelta);
            pDest->tInner.p00 = nullptr;
            pDest->tInner.p08 = nullptr;
            pDest->tInner.p10 = nullptr;
            sub_0000000140686440(&pDest->tInner, &pSource->tInner);
            pDest->nValue = pSource->nValue;
            ++pDest;
        } while (reinterpret_cast<const Entry_00000001406A0600*>(reinterpret_cast<const char*>(pDest) + nDelta) != pLast);
    }
    return pDest;
}

struct TypeInfo_140771620
{
    char pad00[0x28];
    long long nSize;                // 0x28
};

struct TypeHolder_140771620
{
    char pad00[0x78];
    TypeInfo_140771620* pInfo;      // 0x78
};

struct Cluster_14076F7C0
{
    TypeHolder_140771620* pType;    // 0x00
    char pad08[0x20];
    long long nCount;               // 0x28
};

struct Layout_140771620
{
    char pad00[0x18];
    short nExtra;                   // 0x18
};

long sub_000000014076F7C0(Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076F7C0

// Byte size of the source's elements plus the extra ones, with overflow checks: -1 when the count or the product
// does not fit.
// 0x0000000140771620
long long sub_0000000140771620(Layout_140771620* pLayout, Cluster_14076F7C0* pSource)
{
    long long nCount;
    if (!pSource)
    {
        nCount = pLayout->nExtra;
    }
    else
    {
        int nFirst;
        int nSecond;
        int nResult = sub_000000014076F7C0(pSource, *(long long*)(&nSecond), *(long*)(&nFirst));
        long long nBase = nResult;
        if (nResult >= 0)
            nBase = pSource->nCount;
        long long nExtra = pLayout->nExtra;
        if (nBase < 0 || 0x7FFFFFFFFFFFFFFFll - nBase < nExtra)
            nCount = -1;
        else
            nCount = nExtra + nBase;
    }
    long long nSize = pSource->pType->pInfo->nSize;
    if (nCount != 0 && nSize > 0x7FFFFFFFFFFFFFFFll / nCount)
        return -1;
    return nSize * nCount;
}

struct TypeInfo_1407E2740
{
    char pad00[0x28];
    long long nSize;                // 0x28
};

struct TypeHolder_1407E2740
{
    char pad00[0x78];
    TypeInfo_1407E2740* pInfo;      // 0x78
};

struct Source_1407E2740
{
    TypeHolder_1407E2740* pType;    // 0x00
    char pad08[0x20];
    long long nCount;               // 0x28
};

struct Layout_1407E2740
{
    char pad00[0x18];
    short nExtra;                   // 0x18
};

int sub_00000001407E08E0(Source_1407E2740* pSource, int* pFirst, int* pSecond);   // 0x00000001407E08E0

// Byte size of the source's elements plus the extra ones, with overflow checks: -1 when the count or the product
// does not fit.
// 0x00000001407E2740
long long sub_00000001407E2740(Layout_1407E2740* pLayout, Source_1407E2740* pSource)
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
        int nResult = sub_00000001407E08E0(pSource, &nSecond, &nFirst);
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

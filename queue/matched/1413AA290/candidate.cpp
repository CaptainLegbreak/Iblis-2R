struct TocPointerEntry
{
    const char* pszName;
    const void* pData;
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Compares two strings after a prefix they are known to share, and lengthens the prefix by what they share further on.
static int CompareAfterPrefix(const char* pszA, const char* pszB, int* pnPrefix)
{
    int nPrefix = *pnPrefix;
    int nOrder = 0;
    pszA += nPrefix;
    pszB += nPrefix;
    for (;;)
    {
        const int nA = (unsigned char)*pszA++;
        const int nB = (unsigned char)*pszB++;
        nOrder = nA - nB;
        if (nOrder != 0 || nA == 0)
            break;
        ++nPrefix;
    }
    *pnPrefix = nPrefix;
    return nOrder;
}

// Finds a name in the sorted table of contents of a data package whose entries hold pointers, and gives its index or -1.
// The search keeps the prefix that the name shares with both ends, so that it is not compared again.
// 0x00000001413AA290
int sub_00000001413AA290(const char* pszName, const TocPointerEntry* pToc, int nCount)
{
    int nStart = 0;
    int nLimit = nCount;
    int nStartPrefix = 0;
    int nLimitPrefix = 0;
    if (nCount == 0)
        return -1;

    if (CompareAfterPrefix(pszName, pToc[0].pszName, &nStartPrefix) == 0)
        return 0;
    ++nStart;
    --nLimit;
    if (CompareAfterPrefix(pszName, pToc[nLimit].pszName, &nLimitPrefix) == 0)
        return nLimit;

    while (nStart < nLimit)
    {
        const int i = (nStart + nLimit) / 2;
        int nPrefix = MIN(nStartPrefix, nLimitPrefix);
        const int nOrder = CompareAfterPrefix(pszName, pToc[i].pszName, &nPrefix);
        if (nOrder < 0)
        {
            nLimit = i;
            nLimitPrefix = nPrefix;
        }
        else if (nOrder == 0)
        {
            return i;
        }
        else
        {
            nStart = i + 1;
            nStartPrefix = nPrefix;
        }
    }
    return -1;
}

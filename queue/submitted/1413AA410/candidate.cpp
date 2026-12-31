#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct TocEntry
{
    unsigned int nNameOffset;
    unsigned int nDataOffset;
};

struct Toc
{
    unsigned int nCount;            // 0x00
    TocEntry aEntries[2];           // 0x04, as many as the count says
};

struct DataMemory
{
    const void* pFunctions;         // 0x00
    const void* pHeader;            // 0x08
    const void* pToc;               // 0x10
};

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

// Finds a name in the sorted table of contents of a data package whose entries hold offsets, and gives its index or -1.
// The search keeps the prefix that the name shares with both ends, so that it is not compared again.
// 0x00000001413AA120
int sub_00000001413AA120(const char* pszName, const char* pszNames, const TocEntry* pToc, int nCount)
{
    int nStart = 0;
    int nLimit = nCount;
    int nStartPrefix = 0;
    int nLimitPrefix = 0;
    if (nCount == 0)
        return -1;

    if (CompareAfterPrefix(pszName, pszNames + pToc[0].nNameOffset, &nStartPrefix) == 0)
        return 0;
    ++nStart;
    --nLimit;
    if (CompareAfterPrefix(pszName, pszNames + pToc[nLimit].nNameOffset, &nLimitPrefix) == 0)
        return nLimit;

    while (nStart < nLimit)
    {
        const int i = (nStart + nLimit) / 2;
        int nPrefix = MIN(nStartPrefix, nLimitPrefix);
        const int nOrder = CompareAfterPrefix(pszName, pszNames + pToc[i].nNameOffset, &nPrefix);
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

// Finds the named item of a data package; returns it and writes its size, -1 for the last one, whose size isn't known.
// 0x00000001413AA410
const void* sub_00000001413AA410(const DataMemory* pData, const char* pszName, int* pLength)
{
    const Toc* pToc = (Toc*)pData->pToc;
    if (pToc != nullptr)
    {
        const char* pBase = (const char*)pToc;
        int nNumber, nCount = (int)pToc->nCount;
        nNumber = sub_00000001413AA120(pszName, pBase, pToc->aEntries, nCount);
        if (nNumber >= 0)
        {
            const TocEntry* pEntry = pToc->aEntries + nNumber;
            if ((nNumber + 1) < nCount)
                *pLength = (int)(pEntry[1].nDataOffset - pEntry->nDataOffset);
            else
                *pLength = -1;
            return (const void*)(pBase + pEntry->nDataOffset);
        }
        else
        {
            return nullptr;
        }
    }
    else
    {
        return pData->pHeader;
    }
}

// A strided view: nCount elements nStride bytes apart.
struct Stream_140F56020
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Range_140F56020
{
    unsigned int nStart;        // 0x00
    int nLast;                  // 0x04
};

struct Lookup_140F56020
{
    char a00[0x30];
    int* pValues;               // 0x30
    unsigned int nValues;       // 0x38
    char a3C[4];
    Range_140F56020* pRanges;   // 0x40
    unsigned int nRanges;       // 0x48
};

// For every output element, looks up a value: the group index picks a range (clamped to the last range) and the
// offset is clamped to that range. Fails when the lookup has no values or no ranges.
// 0x0000000140F56020
bool sub_0000000140F56020(const Lookup_140F56020* pLookup, const Stream_140F56020* pGroups, const Stream_140F56020* pOffsets,
                          Stream_140F56020* pResults)
{
    const int* pValues = pLookup->pValues;
    const Range_140F56020* pRanges = pLookup->pRanges;
    const unsigned int nRanges = pLookup->nRanges;
    if (!pValues || !pLookup->nValues || !pRanges || !nRanges)
        return false;
    const unsigned int nLastRange = nRanges - 1;
    for (unsigned int i = 0; i < pResults->nCount; ++i)
    {
        const unsigned int nIndex = *reinterpret_cast<const unsigned int*>(pGroups->pData + i * pGroups->nStride);
        const unsigned int nGroup = nLastRange >= nIndex ? nIndex : nLastRange;
        const unsigned int nStart = pRanges[nGroup].nStart;
        int nOffset = *reinterpret_cast<const int*>(pOffsets->pData + i * pOffsets->nStride);
        if (nOffset < 0)
            nOffset = 0;
        else if (nOffset > pRanges[nGroup].nLast)
            nOffset = pRanges[nGroup].nLast;
        *reinterpret_cast<int*>(pResults->pData + i * pResults->nStride) = pValues[nOffset + nStart];
    }
    return true;
}

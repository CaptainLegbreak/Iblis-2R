static inline unsigned long long ParseDigits_140BCEE70(const char* pBegin, const char* pEnd, unsigned long long* pResult, bool* pOverflow)
{
    const char* p = pBegin;
    unsigned long long nResult = 0;
    bool bOverflow = false;
    for (; p < pEnd; ++p)
    {
        unsigned long long nDigit = (unsigned long long)((long long)*p - '0');
        if (nDigit >= 10)
            break;
        unsigned long long nNext = nResult * 10 + nDigit;
        if (nNext < nResult)
            bOverflow = true;
        nResult = nNext;
    }
    *pResult = nResult;
    *pOverflow = bOverflow;
    return p - pBegin;
}

// 0x0000000140BCEE70
unsigned long long sub_0000000140BCEE70(const char* pText, unsigned long long nLength, unsigned long long* pValue, bool* pOverflow)
{
    *pValue = 0;
    *pOverflow = false;
    unsigned long long nIndex = 0;
    for (; nIndex < nLength; ++nIndex)
    {
        if (pText[nIndex] > ' ')
            break;
    }
    if (nIndex >= nLength)
        return 0;

    char cSign = pText[nIndex];
    nIndex += (cSign == '+' || cSign == '-');

    unsigned long long nResult = 0;
    bool bOverflow = false;
    unsigned long long nDigits = ParseDigits_140BCEE70(pText + nIndex, pText + nLength, &nResult, &bOverflow);
    if (nDigits == 0)
        return 0;

    if (cSign == '-')
    {
        if (bOverflow || nResult > 0)
        {
            *pOverflow = true;
            *pValue = 0;
        }
        else
        {
            *pValue = 0 - nResult;
        }
        return nIndex + nDigits;
    }

    if (bOverflow)
    {
        nResult = ~0ull;
        *pOverflow = true;
    }
    *pValue = nResult;
    return nIndex + nDigits;
}

// Reads an unsigned decimal number from text, after spaces and a sign. Returns the number of characters used, or 0
// when there is no number. A number that doesn't fit is replaced by the nearest one that does, and *pClamped is set.

inline int DigitValue(char ch)
{
    return ch - '0';
}

inline unsigned long long ParseDigits(const char* sz, unsigned long long nLength, unsigned int* pValue, bool* pOverflow)
{
    unsigned int nValue = 0;
    *pOverflow = false;
    const char* pAt = sz;
    for (const char* pEnd = sz + nLength; pAt < pEnd; ++pAt)
    {
        unsigned int nDigit = DigitValue(*pAt);
        if (nDigit >= 10)
            break;
        nDigit += nValue * 10;
        if (nDigit < nValue)
            *pOverflow = true;
        nValue = nDigit;
    }
    *pValue = nValue;
    return pAt - sz;
}

inline unsigned int Clamp(unsigned int nValue, bool bOverflow, unsigned int nLimit, unsigned int nResult, bool* pClamped)
{
    if (!bOverflow && nValue <= nLimit)
        return nResult;
    *pClamped = true;
    return nLimit;
}

// 0x0000000140B54150
unsigned long long sub_0000000140B54150(const char* sz, unsigned long long nLength, unsigned int* pResult, bool* pClamped)
{
    *pResult = 0;
    *pClamped = false;
    unsigned long long i = 0;
    while (i < nLength && sz[i] <= ' ')
        ++i;
    if (i >= nLength)
        return 0;
    const bool bNegative = sz[i] == '-';
    i += bNegative || sz[i] == '+';
    bool bOverflow;
    unsigned int nValue;
    const unsigned long long nDigits = ParseDigits(sz + i, nLength - i, &nValue, &bOverflow);
    if (!nDigits)
        return 0;
    *pResult = bNegative ? Clamp(nValue, bOverflow, 0, 0 - nValue, pClamped) : Clamp(nValue, bOverflow, 0xFFFFFFFF, nValue, pClamped);
    return nDigits + i;
}

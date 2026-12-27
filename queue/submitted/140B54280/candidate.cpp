// Reads an unsigned decimal number from text, after spaces and a sign. Returns the number of characters used, or 0
// when there is no number. A number that doesn't fit is replaced by the nearest one that does, and *pClamped is set.

inline unsigned long long DigitValue(long long ch)
{
    return ch - '0';
}

inline unsigned long long ParseDigits(const char* sz, unsigned long long nLength, unsigned long long* pValue, bool* pOverflow)
{
    unsigned long long nValue = 0;
    *pOverflow = false;
    const char* pAt = sz;
    for (const char* pEnd = sz + nLength; pAt < pEnd; ++pAt)
    {
        unsigned long long nDigit = DigitValue(*pAt);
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

inline unsigned long long Clamp(unsigned long long nValue, bool bOverflow, unsigned long long nLimit, unsigned long long nResult, bool* pClamped)
{
    if (!bOverflow && nValue <= nLimit)
        return nResult;
    *pClamped = true;
    return nLimit;
}

// 0x0000000140B54280
unsigned long long sub_0000000140B54280(const char* sz, unsigned long long nLength, unsigned long long* pResult, bool* pClamped)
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
    unsigned long long nValue;
    const unsigned long long nDigits = ParseDigits(sz + i, nLength - i, &nValue, &bOverflow);
    if (!nDigits)
        return 0;
    *pResult = bNegative ? Clamp(nValue, bOverflow, 0, 0 - nValue, pClamped) : Clamp(nValue, bOverflow, 0xFFFFFFFFFFFFFFFF, nValue, pClamped);
    return nDigits + i;
}

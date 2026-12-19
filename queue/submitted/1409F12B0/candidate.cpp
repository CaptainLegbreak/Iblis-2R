extern const signed char g_0000000141660160[];   // 0x0000000141660160

// Parses a signed integer in base nRadix (2 to 36) from [*ppCursor, pEnd): an optional sign, then digits until a
// space, a control byte or a non-digit. Saturates at INT_MAX on overflow, advances *ppCursor past the digits; 0 and
// no advance on a bad radix, an empty string or a lone or doubled sign.
// 0x00000001409F12B0
int sub_00000001409F12B0(const char** ppCursor, const char* pEnd, int nRadix)
{
    const char* p = *ppCursor;
    int nValue = 0;
    bool bNegative = false;
    bool bOverflow = false;
    if (p >= pEnd || (unsigned int)(nRadix - 2) > 34)
        return 0;
    if (((unsigned char)(*p - '+') & 0xFD) == 0)
    {
        bNegative = *p == '-';
        ++p;
        if (p == pEnd || ((unsigned char)(*p - '+') & 0xFD) == 0)
            return 0;
    }
    int nLimit = 0x7FFFFFFF / nRadix;
    signed char nLastDigit = (signed char)(0x7FFFFFFF % nRadix);
    for (; p < pEnd; ++p)
    {
        unsigned char c = (unsigned char)*p;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r' || c == 0)
            break;
        if (c >= 0x80)
            break;
        signed char nDigit = g_0000000141660160[c & 0x7F];
        if (nDigit < 0 || nDigit >= nRadix)
            break;
        if (nValue > nLimit || (nValue == nLimit && nDigit > nLastDigit))
            bOverflow = true;
        else
            nValue = nValue * nRadix + nDigit;
    }
    *ppCursor = p;
    if (bOverflow)
        nValue = 0x7FFFFFFF;
    return bNegative ? -nValue : nValue;
}

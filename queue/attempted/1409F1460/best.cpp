extern const signed char g_0000000141660160[];   // 0x0000000141660160

int sub_00000001409F12B0(const char** ppCursor, const char* pEnd, int nRadix);   // 0x00000001409F12B0

// Divides two integers into a 16.16 fixed-point quotient, rounded to nearest; saturates when the divisor is zero.
inline int FixedDivide_1409F1460(int nNumerator, int nDenominator)
{
    int nSign = 1;
    unsigned long long uNumerator = (unsigned long long)(long long)nNumerator;
    unsigned long long uDenominator = (unsigned long long)(long long)nDenominator;
    if (nNumerator < 0)
    {
        uNumerator = 0 - uNumerator;
        nSign = -nSign;
    }
    if (nDenominator < 0)
    {
        uDenominator = 0 - uDenominator;
        nSign = -nSign;
    }
    unsigned long long uQuotient = uDenominator > 0 ? ((uNumerator << 16) + (uDenominator >> 1)) / uDenominator : 0x7FFFFFFF;
    int nQuotient = (int)uQuotient;
    return nSign < 0 ? (int)(0 - (unsigned int)nQuotient) : nQuotient;
}

// Parses a decimal number into 16.16 fixed point from [*ppCursor, pEnd): an optional sign, an integer part (or
// radix#digits), a fraction after '.', and an exponent after 'E' or 'e' (also radix#digits). nExponent is a starting
// power of ten. Saturates on overflow, returns 0 on underflow or on a malformed number; advances *ppCursor.
// 0x00000001409F1460
int sub_00000001409F1460(const char** ppCursor, const char* pEnd, int nExponent)
{
    const char* p = *ppCursor;
    bool bOverflow = false;
    bool bNegative = false;
    int nInteger = 0;
    int nFraction = 0;
    int nScale = 1;
    if (p >= pEnd)
        return 0;
    if (*p == '-' || *p == '+')
    {
        bNegative = *p == '-';
        ++p;
        if (p == pEnd || *p == '-' || *p == '+')
            return 0;
    }
    if (*p != '.')
    {
        const char* pStart = p;
        const char* q = p;
        nInteger = sub_00000001409F12B0(&q, pEnd, 10);
        if (q == p)
            return 0;
        if (q < pEnd && *q == '#')
        {
            ++q;
            const char* pDigits = q;
            nInteger = sub_00000001409F12B0(&q, pEnd, nInteger);
            if (q == pDigits)
                return 0;
        }
        p = q;
        if (p == pStart)
            return 0;
        if (nInteger > 0x7FFF)
            bOverflow = true;
        else
            nInteger <<= 16;
    }
    if (p < pEnd && *p == '.')
    {
        for (++p; p < pEnd; ++p)
        {
            unsigned char c = (unsigned char)*p;
            if (c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r' || c == 0)
                break;
            if (c >= 0x80)
                break;
            signed char nDigit = g_0000000141660160[c & 0x7F];
            if ((unsigned char)nDigit > 9)
                break;
            if (nScale < 0xCCCCCCC && nFraction < 0xCCCCCCC)
            {
                nFraction = nFraction * 10 + nDigit;
                if (nInteger == 0 && nExponent > 0)
                    --nExponent;
                else
                    nScale *= 10;
            }
        }
    }
    bool bUnderflow = false;
    const char* pExponent = p + 1;
    if (pExponent < pEnd && (*p == 'E' || *p == 'e'))
    {
        const char* q = pExponent;
        int nPower = sub_00000001409F12B0(&q, pEnd, 10);
        if (q == pExponent)
            return 0;
        if (q < pEnd && *q == '#')
        {
            ++q;
            const char* pDigits = q;
            nPower = sub_00000001409F12B0(&q, pEnd, nPower);
            if (q == pDigits)
                return 0;
        }
        p = q;
        if (pExponent == p)
            return 0;
        if (nPower > 1000)
            bOverflow = true;
        else if (nPower < -1000)
            bUnderflow = true;
        else
            nExponent += nPower;
    }
    *ppCursor = p;
    if (nInteger == 0 && nFraction == 0)
        return 0;
    if (bOverflow)
    {
Saturate:
        nInteger = 0x7FFFFFFF;
    }
    else
    {
        if (bUnderflow)
            return 0;
        for (; nExponent > 0; --nExponent)
        {
            if (nInteger >= 0xCCCCCCC)
                goto Saturate;
            nInteger *= 10;
            if (nFraction >= 0xCCCCCCC)
            {
                if (nScale == 1)
                    goto Saturate;
                nScale /= 10;
            }
            else
                nFraction *= 10;
        }
        for (; nExponent < 0; ++nExponent)
        {
            nInteger /= 10;
            if (nScale < 0xCCCCCCC)
                nScale *= 10;
            else
                nFraction /= 10;
            if (nInteger == 0 && nFraction == 0)
                return 0;
        }
        if (nFraction != 0)
            nInteger += FixedDivide_1409F1460(nFraction, nScale);
    }
    return bNegative ? -nInteger : nInteger;
}

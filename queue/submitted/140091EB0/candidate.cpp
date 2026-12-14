static const char s_aDigitPairs[] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// Writes a decimal exponent (sign, then one to three digits) and returns the end of the text.
// 0x0000000140091EB0
char* sub_0000000140091EB0(int nExponent, char* pOut)
{
    if (nExponent < 0)
    {
        *pOut++ = '-';
        nExponent = -nExponent;
    }
    if (nExponent >= 100)
    {
        *pOut = (char)('0' + nExponent / 100);
        const char* pPair = &s_aDigitPairs[(nExponent % 100) * 2];
        pOut[1] = pPair[0];
        pOut[2] = pPair[1];
        return pOut + 3;
    }
    if (nExponent >= 10)
    {
        const char* pPair = &s_aDigitPairs[nExponent * 2];
        pOut[0] = pPair[0];
        pOut[1] = pPair[1];
        return pOut + 2;
    }
    *pOut = (char)('0' + nExponent);
    return pOut + 1;
}

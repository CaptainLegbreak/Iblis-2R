static const char s_aDigitPairs[] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// Writes an unsigned 32-bit value in decimal, two digits at a time from the pair table, and returns the end of the text.
// 0x0000000140091050
char* sub_0000000140091050(unsigned int nValue, char* pBuffer)
{
    const char* cDigitsLut = s_aDigitPairs;
    if (nValue < 10000)
    {
        const unsigned int d1 = (nValue / 100) << 1;
        const unsigned int d2 = (nValue % 100) << 1;
        if (nValue >= 1000)
            *pBuffer++ = cDigitsLut[d1];
        if (nValue >= 100)
            *pBuffer++ = cDigitsLut[d1 + 1];
        if (nValue >= 10)
            *pBuffer++ = cDigitsLut[d2];
        *pBuffer++ = cDigitsLut[d2 + 1];
    }
    else if (nValue < 100000000)
    {
        // value = bbbbcccc
        const unsigned int b = nValue / 10000;
        const unsigned int c = nValue % 10000;
        const unsigned int d1 = (b / 100) << 1;
        const unsigned int d2 = (b % 100) << 1;
        const unsigned int d3 = (c / 100) << 1;
        const unsigned int d4 = (c % 100) << 1;
        if (nValue >= 10000000)
            *pBuffer++ = cDigitsLut[d1];
        if (nValue >= 1000000)
            *pBuffer++ = cDigitsLut[d1 + 1];
        if (nValue >= 100000)
            *pBuffer++ = cDigitsLut[d2];
        *pBuffer++ = cDigitsLut[d2 + 1];
        *pBuffer++ = cDigitsLut[d3];
        *pBuffer++ = cDigitsLut[d3 + 1];
        *pBuffer++ = cDigitsLut[d4];
        *pBuffer++ = cDigitsLut[d4 + 1];
    }
    else
    {
        // value = aabbbbcccc in decimal
        const unsigned int a = nValue / 100000000; // 1 to 42
        nValue %= 100000000;
        if (a >= 10)
        {
            const unsigned int i = a << 1;
            *pBuffer++ = cDigitsLut[i];
            *pBuffer++ = cDigitsLut[i + 1];
        }
        else
            *pBuffer++ = (char)('0' + (char)a);
        const unsigned int b = nValue / 10000; // 0 to 9999
        const unsigned int c = nValue % 10000; // 0 to 9999
        const unsigned int d1 = (b / 100) << 1;
        const unsigned int d2 = (b % 100) << 1;
        const unsigned int d3 = (c / 100) << 1;
        const unsigned int d4 = (c % 100) << 1;
        *pBuffer++ = cDigitsLut[d1];
        *pBuffer++ = cDigitsLut[d1 + 1];
        *pBuffer++ = cDigitsLut[d2];
        *pBuffer++ = cDigitsLut[d2 + 1];
        *pBuffer++ = cDigitsLut[d3];
        *pBuffer++ = cDigitsLut[d3 + 1];
        *pBuffer++ = cDigitsLut[d4];
        *pBuffer++ = cDigitsLut[d4 + 1];
    }
    return pBuffer;
}

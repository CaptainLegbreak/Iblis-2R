static const char s_aDigitPairs[] =
    "0001020304050607080910111213141516171819"
    "2021222324252627282930313233343536373839"
    "4041424344454647484950515253545556575859"
    "6061626364656667686970717273747576777879"
    "8081828384858687888990919293949596979899";

// Writes an unsigned 64-bit value in decimal, two digits at a time from the pair table, and returns the end of the text.
// 0x00000001400912C0
char* sub_00000001400912C0(unsigned long long nValue, char* pBuffer)
{
    const char* cDigitsLut = s_aDigitPairs;
    const unsigned long long kTen8 = 100000000;
    const unsigned long long kTen9 = kTen8 * 10;
    const unsigned long long kTen10 = kTen8 * 100;
    const unsigned long long kTen11 = kTen8 * 1000;
    const unsigned long long kTen12 = kTen8 * 10000;
    const unsigned long long kTen13 = kTen8 * 100000;
    const unsigned long long kTen14 = kTen8 * 1000000;
    const unsigned long long kTen15 = kTen8 * 10000000;
    const unsigned long long kTen16 = kTen8 * kTen8;

    if (nValue < kTen8)
    {
        unsigned int v = (unsigned int)nValue;
        if (v < 10000)
        {
            const unsigned int d1 = (v / 100) << 1;
            const unsigned int d2 = (v % 100) << 1;
            if (v >= 1000)
                *pBuffer++ = cDigitsLut[d1];
            if (v >= 100)
                *pBuffer++ = cDigitsLut[d1 + 1];
            if (v >= 10)
                *pBuffer++ = cDigitsLut[d2];
            *pBuffer++ = cDigitsLut[d2 + 1];
        }
        else
        {
            // value = bbbbcccc
            const unsigned int b = v / 10000;
            const unsigned int c = v % 10000;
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
    }
    else if (nValue < kTen16)
    {
        const unsigned int v0 = (unsigned int)(nValue / kTen8);
        const unsigned int v1 = (unsigned int)(nValue % kTen8);

        const unsigned int b0 = v0 / 10000;
        const unsigned int c0 = v0 % 10000;
        const unsigned int d1 = (b0 / 100) << 1;
        const unsigned int d2 = (b0 % 100) << 1;
        const unsigned int d3 = (c0 / 100) << 1;
        const unsigned int d4 = (c0 % 100) << 1;

        const unsigned int b1 = v1 / 10000;
        const unsigned int c1 = v1 % 10000;
        const unsigned int d5 = (b1 / 100) << 1;
        const unsigned int d6 = (b1 % 100) << 1;
        const unsigned int d7 = (c1 / 100) << 1;
        const unsigned int d8 = (c1 % 100) << 1;

        if (nValue >= kTen15)
            *pBuffer++ = cDigitsLut[d1];
        if (nValue >= kTen14)
            *pBuffer++ = cDigitsLut[d1 + 1];
        if (nValue >= kTen13)
            *pBuffer++ = cDigitsLut[d2];
        if (nValue >= kTen12)
            *pBuffer++ = cDigitsLut[d2 + 1];
        if (nValue >= kTen11)
            *pBuffer++ = cDigitsLut[d3];
        if (nValue >= kTen10)
            *pBuffer++ = cDigitsLut[d3 + 1];
        if (nValue >= kTen9)
            *pBuffer++ = cDigitsLut[d4];

        *pBuffer++ = cDigitsLut[d4 + 1];
        *pBuffer++ = cDigitsLut[d5];
        *pBuffer++ = cDigitsLut[d5 + 1];
        *pBuffer++ = cDigitsLut[d6];
        *pBuffer++ = cDigitsLut[d6 + 1];
        *pBuffer++ = cDigitsLut[d7];
        *pBuffer++ = cDigitsLut[d7 + 1];
        *pBuffer++ = cDigitsLut[d8];
        *pBuffer++ = cDigitsLut[d8 + 1];
    }
    else
    {
        const unsigned int a = (unsigned int)(nValue / kTen16); // 1 to 1844
        nValue %= kTen16;

        if (a < 10)
            *pBuffer++ = (char)('0' + (char)a);
        else if (a < 100)
        {
            const unsigned int i = a << 1;
            *pBuffer++ = cDigitsLut[i];
            *pBuffer++ = cDigitsLut[i + 1];
        }
        else if (a < 1000)
        {
            *pBuffer++ = (char)('0' + (char)(a / 100));

            const unsigned int i = (a % 100) << 1;
            *pBuffer++ = cDigitsLut[i];
            *pBuffer++ = cDigitsLut[i + 1];
        }
        else
        {
            const unsigned int i = (a / 100) << 1;
            const unsigned int j = (a % 100) << 1;
            *pBuffer++ = cDigitsLut[i];
            *pBuffer++ = cDigitsLut[i + 1];
            *pBuffer++ = cDigitsLut[j];
            *pBuffer++ = cDigitsLut[j + 1];
        }

        const unsigned int v0 = (unsigned int)(nValue / kTen8);
        const unsigned int v1 = (unsigned int)(nValue % kTen8);

        const unsigned int b0 = v0 / 10000;
        const unsigned int c0 = v0 % 10000;
        const unsigned int d1 = (b0 / 100) << 1;
        const unsigned int d2 = (b0 % 100) << 1;
        const unsigned int d3 = (c0 / 100) << 1;
        const unsigned int d4 = (c0 % 100) << 1;

        const unsigned int b1 = v1 / 10000;
        const unsigned int c1 = v1 % 10000;
        const unsigned int d5 = (b1 / 100) << 1;
        const unsigned int d6 = (b1 % 100) << 1;
        const unsigned int d7 = (c1 / 100) << 1;
        const unsigned int d8 = (c1 % 100) << 1;

        *pBuffer++ = cDigitsLut[d1];
        *pBuffer++ = cDigitsLut[d1 + 1];
        *pBuffer++ = cDigitsLut[d2];
        *pBuffer++ = cDigitsLut[d2 + 1];
        *pBuffer++ = cDigitsLut[d3];
        *pBuffer++ = cDigitsLut[d3 + 1];
        *pBuffer++ = cDigitsLut[d4];
        *pBuffer++ = cDigitsLut[d4 + 1];
        *pBuffer++ = cDigitsLut[d5];
        *pBuffer++ = cDigitsLut[d5 + 1];
        *pBuffer++ = cDigitsLut[d6];
        *pBuffer++ = cDigitsLut[d6 + 1];
        *pBuffer++ = cDigitsLut[d7];
        *pBuffer++ = cDigitsLut[d7 + 1];
        *pBuffer++ = cDigitsLut[d8];
        *pBuffer++ = cDigitsLut[d8 + 1];
    }

    return pBuffer;
}

// Scales nValue by nMultiplier / nDivisor without overflowing 32 bits where it can avoid a 64-bit divide.
// 0x0000000140116EB0
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor <= nValue >> 4)
            return nValue / nDivisor * nMultiplier;
        return (int)((long long)nValue * nMultiplier / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

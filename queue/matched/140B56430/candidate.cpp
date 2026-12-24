// Counts the decimal digits of an unsigned 64-bit value (values of 10^16 and up count as 17).

// 0x0000000140B56430
int sub_0000000140B56430(unsigned long long nValue)
{
    if (nValue >= 10000000000000000ULL) return 17;
    if (nValue >= 1000000000000000ULL) return 16;
    if (nValue >= 100000000000000ULL) return 15;
    if (nValue >= 10000000000000ULL) return 14;
    if (nValue >= 1000000000000ULL) return 13;
    if (nValue >= 100000000000ULL) return 12;
    if (nValue >= 10000000000ULL) return 11;
    if (nValue >= 1000000000ULL) return 10;
    if (nValue >= 100000000ULL) return 9;
    if (nValue >= 10000000ULL) return 8;
    if (nValue >= 1000000ULL) return 7;
    if (nValue >= 100000ULL) return 6;
    if (nValue >= 10000ULL) return 5;
    if (nValue >= 1000ULL) return 4;
    if (nValue >= 100ULL) return 3;
    return nValue < 10 ? 1 : 2;
}

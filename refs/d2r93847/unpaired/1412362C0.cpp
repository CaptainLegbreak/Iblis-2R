// The number of decimal digits of an unsigned 64-bit value below 10^17 (17 for anything larger).

// 0x00000001412362C0
int sub_00000001412362C0(unsigned long long nValue)
{
    if (nValue >= 10000000000000000ull)
    {
        return 17;
    }
    if (nValue >= 1000000000000000ull)
    {
        return 16;
    }
    if (nValue >= 100000000000000ull)
    {
        return 15;
    }
    if (nValue >= 10000000000000ull)
    {
        return 14;
    }
    if (nValue >= 1000000000000ull)
    {
        return 13;
    }
    if (nValue >= 100000000000ull)
    {
        return 12;
    }
    if (nValue >= 10000000000ull)
    {
        return 11;
    }
    if (nValue >= 1000000000ull)
    {
        return 10;
    }
    if (nValue >= 100000000ull)
    {
        return 9;
    }
    if (nValue >= 10000000ull)
    {
        return 8;
    }
    if (nValue >= 1000000ull)
    {
        return 7;
    }
    if (nValue >= 100000ull)
    {
        return 6;
    }
    if (nValue >= 10000ull)
    {
        return 5;
    }
    if (nValue >= 1000ull)
    {
        return 4;
    }
    if (nValue >= 100ull)
    {
        return 3;
    }
    return nValue >= 10 ? 2 : 1;
}

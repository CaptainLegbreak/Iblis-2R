// Lower-cases an ASCII letter; other bytes pass through.
static __forceinline unsigned char ToLowerAscii(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 'Z' - 'A' ? (unsigned char)(c + ('a' - 'A')) : c;
}

// Compares two strings ignoring ASCII case; a null string sorts before any other.
// 0x0000000141435570
int sub_0000000141435570(const char* pLeft, const char* pRight)
{
    if (!pLeft)
        {
        if (pRight)
            return -1;
        return 0;
    }
    if (!pRight)
        return 1;
    unsigned char cLeft = *pLeft;
    unsigned char cRight = *pRight;
    while (cLeft)
    {
        if (!cRight)
            return 1;
        int nDiff = ToLowerAscii(cLeft) - ToLowerAscii(cRight);
        if (nDiff)
            return nDiff;
        cLeft = *++pLeft;
        cRight = *++pRight;
    }
    if (cRight)
        return -1;
    return 0;
}

inline unsigned char ToLower_140BC6020(unsigned char c)
{
    return (unsigned int)((char)c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}

// Compares up to nCount characters of the two strings without regard to ASCII case; returns the difference of the
// first lowered characters that differ (or of the end of the first string), else 0.
// 0x0000000140BC6020
int sub_0000000140BC6020(const char* szFirst, const char* szSecond, unsigned long long nCount)
{
    const unsigned char* p1 = (const unsigned char*)szFirst;
    const unsigned char* p2 = (const unsigned char*)szSecond;
    while (nCount)
    {
        int c1 = ToLower_140BC6020(*p1++);
        --nCount;
        int c2 = ToLower_140BC6020(*p2++);
        if (!c1 || c1 != c2)
            return c1 - c2;
    }
    return 0;
}
